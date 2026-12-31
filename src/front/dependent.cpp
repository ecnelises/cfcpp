#include "front/diagnostic.hpp"
#include "front/match.hpp"
#include "front/odr.hpp"
#include <algorithm>
#include <climits>

namespace cf::front {
// A single positional representation is used for free and member
// templates. Each pack occupies one slot, independent of its expansion.
// [temp.param] A function may deduce or default later parameters.
bool supported_template_parameters(std::span<const TemplateParam> params,
                                   bool function) {
  for (size_t i = 0; i < params.size(); ++i) {
    auto &param = params[i];
    if (param.pack &&
        (param.has_default() || (!function && i + 1 != params.size())))
      return false;
    if (!param.type && !DependentValue::supported(param))
      return false;
    if (!param.template_params)
      continue;
    if ((param.pack && param.template_kind != TemplateKind::Concept) ||
        param.template_params->empty() ||
        (!param.template_constraint.empty() && !param.template_constraint_expr))
      return false;
    if ((param.template_kind != TemplateKind::Type &&
         param.template_kind != TemplateKind::Concept) ||
        !supported_template_parameters(*param.template_params))
      return false;
    for (auto &inner : *param.template_params)
      if (inner.has_default() && !inner.default_type && !inner.default_value)
        return false;
  }
  return true;
}

const Loc &TemplateParam::default_site() const {
  if (!fallback.empty())
    return fallback.front().loc;
  return default_type ? default_type->loc : default_value->loc;
}

Tokens TemplateParam::default_tokens(const Template &def) const {
  // A standalone declaration image retains bound defaults without the
  // original token stream. Project them against their declaring head.
  if (!fallback.empty())
    return fallback;
  const auto &head = default_context ? *default_context : def;
  if (default_type)
    return default_type->canonical_tokens(head);
  return default_value ? default_value->canonical_tokens(head) : Tokens{};
}

// [temp.arg.template] Bind a template name at its declaration site.
// Parameter references retain the slot in the lexical head. A qualified
// name with a dependent prefix still needs the ordinary parser.
std::optional<DependentType> TemplateMatch::template_reference(
    Context &ctx, const Template &def, const TemplateParam &param,
    std::span<const Token> tokens, size_t visible) {
  if (tokens.empty() || param.template_kind == TemplateKind::Variable)
    return {};
  DependentType result;
  result.loc = tokens.front().loc;
  if (tokens.front().id()) {
    auto params = std::span(def.params).first(visible);
    auto p =
        std::ranges::find(params, tokens.front().text, &TemplateParam::name);
    if (p != params.end()) {
      if (tokens.size() != 1 || !p->template_params || p->pack ||
          p->template_kind != param.template_kind)
        return {};
      result.parameter = size_t(p - params.begin());
      return result;
    }
  }
  bool want_name = !tokens.front().is("::");
  for (auto &tok : tokens) {
    if (want_name ? (!tok.id() || keyword(tok.text)) : !tok.is("::"))
      return {};
    want_name = !want_name;
  }
  if (want_name)
    return {};
  Parser lexical(ctx, Tokens(tokens.begin(), tokens.end()));
  lexical.ns = def.scope;
  lexical.scopes = def.environment;
  lexical.owner = def.owner;
  try {
    auto t = lexical.template_argument(param);
    if (t && t->deduction && t->deduction->kind() == param.template_kind &&
        !t->deduction->owner && lexical.done()) {
      result.fixed = t;
      return result;
    }
  } catch (const Error &) {
    // Resolve other dependent or inaccessible names at substitution.
  }
  return {};
}

// Bind a non-dependent type name before the importing context can
// introduce a different declaration with that spelling. An unbound or
// dependent nested-name-specifier still requires the full type parser.
Ty TemplateMatch::fixed_named_type(Context &ctx, const Template &def,
                                   std::span<const Token> &tokens,
                                   const ValueScope *names) {
  if (def.owner || def.is_concept || def.guide || def.constructor)
    return nullptr;
  size_t end = tokens.front().is("::") ? 1 : 0;
  for (;;) {
    if (end == tokens.size() || !tokens[end].id() ||
        keyword(tokens[end].text) ||
        std::ranges::find(def.params, tokens[end].text, &TemplateParam::name) !=
            def.params.end())
      return nullptr;
    ++end;
    if (end == tokens.size() || !tokens[end].is("::"))
      break;
    ++end;
  }
  if (end != tokens.size() && tokens[end].is("<"))
    return nullptr;
  Parser lexical(ctx, Tokens(tokens.begin(), tokens.begin() + end));
  lexical.ns = def.scope;
  lexical.scopes = def.environment;
  const auto &root = tokens.front();
  // [temp.res] A type found in the enclosing namespace does not
  // participate if a member of a nearer class hides it. A concrete
  // base specialization may require instantiation to settle lookup.
  if (names && !root.is("::")) {
    for (auto scope = names->class_lookup; scope; scope = scope->outer) {
      if (scope->members.contains(root.text))
        return nullptr;
      for (auto &base : scope->bases) {
        if (auto type = base.type.fixed) {
          if (type->object() &&
              lexical.member_owner(type->record, root.text, root.loc))
            return nullptr;
        } else if (!base.type.dependent(def))
          return nullptr;
      }
    }
  }
  Ty t = nullptr;
  try {
    auto name = lexical.qualified_id();
    t = lexical.lookup_type(name, false, &root.loc);
    if (!t || t != t->plain)
      return nullptr;
    // Check the written alias, including its naming class. The underlying
    // type alone cannot encode private inheritance or a friend grant.
    lexical.require_type_access(name, tokens[end - 1].loc);
  } catch (const Error &e) {
    if (e.code == "E.member.access")
      return nullptr;
    throw;
  }
  if (t->k != K::Null && !DependentValue::scalar_name(t->k).empty()) {
    tokens = tokens.subspan(end);
    return t;
  }
  if (t->k == K::Enum) {
    if (t->unit_local || t->name.contains(".__local."))
      return nullptr;
    if (auto it = ctx.type_access.find(t->name);
        it != ctx.type_access.end() && it->second.second != Access::Public)
      return nullptr;
    tokens = tokens.subspan(end);
    return t;
  }
  if (!t->object() || t->record->primary_template || t->record->enclosing ||
      t->record->enclosing_function || t->record->lambda)
    return nullptr;
  tokens = tokens.subspan(end);
  return t;
}

namespace {
bool qualifiers(const Context &ctx, std::span<const Token> &tokens,
                DependentType::Cv &cv) {
  while (!tokens.empty() && tokens.front().object_qualifier()) {
    auto &token = tokens.front();
    if (token.is("__unaligned") && !ctx.opt.target.windows_x64())
      return false;
    auto &flag = token.is("const")      ? cv.constant
                 : token.is("volatile") ? cv.vol
                                        : cv.unaligned;
    if (flag)
      return false;
    flag = true;
    tokens = tokens.subspan(1);
  }
  return true;
}
// A type-id can return to the expression grammar through decltype,
// a bound or a constant argument. Preserve the function's names and
// record packs at the ellipsis that owns the embedded expression.
ValueScope operand_scope(const ValueScope *names, PackExpansion *active) {
  auto result = names ? *names : ValueScope{};
  result.expansion = active;
  ++result.type_depth;
  return result;
}
void append(DependentType &base, const DependentType &outer);
} // namespace

const DependentType *ValueScope::type_alias(const Template &def,
                                            string_view name) const {
  if ((aliases.empty() && block_aliases.empty()) ||
      std::ranges::find(method_params, name) != method_params.end() ||
      std::ranges::find(def.params, name, &TemplateParam::name) !=
          def.params.end())
    return nullptr;
  auto local =
      std::ranges::find(block_aliases, name, &DependentClass::Alias::name);
  if (local != block_aliases.end())
    return &local->type;
  return member_alias(name);
}

const DependentType *ValueScope::member_alias(string_view name) const {
  auto it = std::ranges::find(aliases, name, &DependentClass::Alias::name);
  return it == aliases.end() ? nullptr : &it->type;
}

size_t ValueScope::class_name_length(const Template &def,
                                     std::span<const Token> tokens) const {
  if (injected_name.empty() || tokens.empty())
    return 0;
  size_t at = 0;
  bool qualified = !tokens.front().is(injected_name);
  if (qualified) {
    if (!class_head || !(tokens.front().id() || tokens.front().is("::")))
      return 0;
    bool global = tokens.front().is("::");
    if (global)
      ++at;
    else if (tokens.size() < 3 || !tokens[1].is("::") ||
             member_alias(tokens.front().text) ||
             std::ranges::find(def.params, tokens.front().text,
                               &TemplateParam::name) != def.params.end())
      return 0;
    auto path = ModuleVisibility::relative(def.name);
    for (;;) {
      auto i = path.find("::");
      if (i == string_view::npos)
        break;
      if (at + 1 >= tokens.size() || !tokens[at].is(path.substr(0, i)) ||
          !tokens[at + 1].is("::"))
        return 0;
      at += 2;
      path.remove_prefix(i + 2);
    }
    if (path != injected_name || at >= tokens.size() ||
        !tokens[at].is(injected_name))
      return 0;
  }
  ++at;
  if (qualified && (at == tokens.size() || !tokens[at].is("<")))
    return 0;
  return at;
}

// [temp.dep.type] Do this before substitution. Two slots with equal
// arguments in a particular specialization can still denote different
// types in a constraint. Only project an alias that preserves the slot.
size_t ValueScope::injected_id(const Template &def,
                               std::span<const Token> tokens) const {
  auto at = class_name_length(def, tokens);
  if (!at || at == tokens.size() || !tokens[at].is("<"))
    return at;
  if (!class_head || class_head->params.size() > def.params.size() ||
      def.partial)
    return 0;
  ++at;
  for (size_t i = 0; i < class_head->params.size(); ++i) {
    auto &param = def.params[i];
    if (i && (at == tokens.size() || !tokens[at++].is(",")))
      return 0;
    if (at == tokens.size())
      return 0;
    auto &arg = tokens[at++];
    if (!arg.is(param.name)) {
      auto alias = type_alias(def, arg.text);
      if (!param.type || param.pack || param.template_params || !alias ||
          alias->parameter != i || alias->pack_index ||
          !alias->layers.empty() || alias->cv != DependentType::Cv{} ||
          !alias->member_path.empty())
        return 0;
    }
    if (param.pack && (at == tokens.size() || !tokens[at++].is("...")))
      return 0;
  }
  return at < tokens.size() && tokens[at].is(">") ? at + 1 : 0;
}

// A nested-name-specifier can reach the class through one or more
// earlier aliases. Stop before the first actual member of that class.
size_t ValueScope::current_qualifier(const Template &def,
                                     std::span<const Token> tokens) const {
  if (tokens.size() < 3 || injected_name.empty())
    return 0;
  auto self_alias = [](const DependentType *type) {
    return type && type->self_type && type->layers.empty() &&
           type->member_path.empty();
  };
  auto at = injected_id(def, tokens);
  if (!at && self_alias(type_alias(def, tokens.front().text)))
    at = 1;
  if (!at || at + 1 >= tokens.size() || !tokens[at].is("::"))
    return 0;
  while (at + 3 < tokens.size() && tokens[at + 2].is("::") &&
         self_alias(member_alias(tokens[at + 1].text)))
    at += 2;
  return at + 1;
}

// Use the ordinary template argument parser so that nested closing
// angles, grouped shifts and braced expressions have identical boundaries.
vector<Tokens> TemplateMatch::take_arguments(Context &ctx,
                                             std::span<const Token> &tokens) {
  Parser parser(ctx, Tokens(tokens.begin(), tokens.end()));
  auto args = parser.template_args();
  tokens = tokens.last(parser.tokens.size() - parser.pos);
  return args;
}

std::optional<DependentType>
DependentType::parse(Context &ctx, const Template &def,
                     std::span<const Token> tokens, unsigned depth,
                     string_view self_name, PackExpansion *expansion,
                     bool allow_placeholder, const ValueScope *names,
                     DependentType *specifiers) {
  if (depth >= 96)
    return {};
  DependentType result;
  bool has_typename = false;
  if (!qualifiers(ctx, tokens, result.cv) || tokens.empty())
    return {};
  if (allow_placeholder && tokens.front().is("auto")) {
    result.loc = tokens.front().loc;
    result.placeholder = DeducedType::Auto;
    tokens = tokens.subspan(1);
    if (!qualifiers(ctx, tokens, result.cv))
      return {};
    if (specifiers)
      *specifiers = result;
    return declarator(ctx, def, std::move(result), tokens, expansion, names);
  }
  if (allow_placeholder && tokens.size() == 4 && result.cv == Cv{} &&
      tokens[0].is("decltype") && tokens[1].is("(") && tokens[2].is("auto") &&
      tokens[3].is(")")) {
    result.loc = tokens.front().loc;
    result.placeholder = DeducedType::DecltypeAuto;
    if (specifiers)
      *specifiers = result;
    return result;
  }
  if (tokens.front().is("typename")) {
    has_typename = true;
    tokens = tokens.subspan(1);
    if (!qualifiers(ctx, tokens, result.cv) || tokens.empty())
      return {};
  }
  if (!(tokens.front().id() || tokens.front().is("::")))
    return {};
  auto &leaf = tokens.front();
  result.loc = leaf.loc;
  auto is_fundamental = [&](const string &w) {
    return w == "signed" || w == "unsigned" || w == "short" || w == "long" ||
           w == "char" || w == "int" || w == "double" ||
           ctx.types.sized_integer(w);
  };
  const DependentType *alias = nullptr;
  auto param = std::ranges::find(def.params, leaf.text, &TemplateParam::name);
  auto current = names ? *names : ValueScope{};
  if (current.injected_name.empty() && !self_name.empty()) {
    current.injected_name = self_name;
    current.class_head = &def;
  }
  auto qualifier = current.current_qualifier(def, tokens);
  if (qualifier && (alias = current.member_alias(tokens[qualifier].text))) {
    tokens = tokens.subspan(qualifier + 1);
    has_typename = false;
  } else if (param != def.params.end()) {
    if (param->template_params) {
      if (param->template_kind != TemplateKind::Type || param->pack ||
          param->template_params->empty() || tokens.size() < 3 ||
          !tokens[1].is("<"))
        return {};
      tokens = tokens.subspan(1);
      auto args = TemplateMatch::take_arguments(ctx, tokens);
      const auto &head = *param->template_params;
      if (!head.back().pack && args.size() > head.size())
        return {};
      for (size_t i = args.size(); i < head.size(); ++i)
        if (!head[i].pack && !head[i].has_default())
          return {};
      result.ttp_param = size_t(param - def.params.begin());
      for (size_t ai = 0; ai < args.size(); ++ai) {
        const auto &tp = head[std::min(ai, head.size() - 1)];
        std::span<const Token> arg = args[ai];
        if (arg.empty())
          return {};
        auto &packs = result.ttp_expansions.emplace_back();
        bool expand = tp.pack && arg.size() > 1 && arg.back().is("...");
        if (expand)
          arg = arg.first(arg.size() - 1);
        auto active = expand ? &packs : expansion;
        if (tp.template_params) {
          auto ref = TemplateMatch::template_reference(ctx, def, tp, arg,
                                                       def.params.size());
          if (!ref)
            return {};
          result.ttp_args.emplace_back(std::move(*ref));
        } else if (tp.type) {
          auto at = DependentType::parse(ctx, def, arg, depth + 1, self_name,
                                         active, false, names);
          if (!at)
            return {};
          result.ttp_args.emplace_back(std::move(*at));
        } else {
          auto av = DependentValue::parse(ctx, def, arg, ValueForm::Expression,
                                          operand_scope(names, active));
          if (!av)
            return {};
          result.ttp_args.emplace_back(std::move(av));
        }
        if (expand && packs.empty())
          return {};
      }
    } else if (!param->type) {
      return {};
    } else if (param->pack) {
      if (expansion &&
          !(tokens.size() >= 3 && tokens[1].is("...") && tokens[2].is("["))) {
        result.parameter = param - def.params.begin();
        expansion->add(*result.parameter);
        tokens = tokens.subspan(1);
      } else {
        if (tokens.size() < 4 || !tokens[1].is("...") || !tokens[2].is("["))
          return {};
        int bd = 1, pd = 0, brd = 0;
        size_t close = 3;
        while (close < tokens.size() && bd > 0) {
          auto &t = tokens[close];
          if (t.is("["))
            ++bd;
          else if (t.is("]"))
            --bd;
          else if (t.is("("))
            ++pd;
          else if (t.is(")") && pd > 0)
            --pd;
          else if (t.is("{"))
            ++brd;
          else if (t.is("}") && brd > 0)
            --brd;
          if (bd > 0)
            ++close;
        }
        if (bd != 0 || pd != 0 || brd != 0 || close <= 3)
          return {};
        auto idx = DependentValue::parse(ctx, def, tokens.subspan(3, close - 3),
                                         ValueForm::Expression,
                                         operand_scope(names, expansion));
        if (!idx)
          return {};
        result.parameter = param - def.params.begin();
        result.pack_index = std::move(idx);
        tokens = tokens.subspan(close + 1);
      }
    } else {
      result.parameter = param - def.params.begin();
      tokens = tokens.subspan(1);
    }
  } else if (names && std::ranges::find(names->static_members, leaf.text) !=
                          names->static_members.end()) {
    // Ordinary type lookup cannot pass a class member of the same name.
    return {};
  } else if (names && (alias = names->type_alias(def, leaf.text))) {
    tokens = tokens.subspan(1);
  } else if (auto n = current.injected_id(def, tokens)) {
    result.self_type = true;
    tokens = tokens.subspan(n);
  } else if (!self_name.empty() && leaf.is(self_name) &&
             (!names || !names->class_head)) {
    return {};
  } else if (leaf.is("decltype") && tokens.size() >= 3 && tokens[1].is("(")) {
    int pd = 1, bd = 0, brd = 0;
    size_t close = 2;
    while (close < tokens.size() && pd > 0) {
      auto &t = tokens[close];
      if (t.is("("))
        ++pd;
      else if (t.is(")"))
        --pd;
      else if (t.is("["))
        ++bd;
      else if (t.is("]") && bd > 0)
        --bd;
      else if (t.is("{"))
        ++brd;
      else if (t.is("}") && brd > 0)
        --brd;
      if (pd > 0)
        ++close;
    }
    if (pd != 0 || bd != 0 || brd != 0 || close <= 2)
      return {};
    auto inner = tokens.subspan(2, close - 2);
    if (inner.size() == 1 && inner[0].is("auto"))
      return {};
    if (inner.size() == 1 && inner[0].is("nullptr")) {
      result.fixed = ctx.types[K::Null];
    } else {
      auto expr = DependentValue::parse(ctx, def, inner, ValueForm::Expression,
                                        operand_scope(names, expansion));
      if (!expr)
        return {};
      result.decltype_expr = std::move(expr);
    }
    tokens = tokens.subspan(close + 1);
  } else if (is_fundamental(leaf.text)) {
    bool sg = false, us = false;
    bool sized = false;
    int longs = 0, shorts = 0;
    Ty base = nullptr;
    while (!tokens.empty()) {
      auto &w = tokens.front();
      if (w.object_qualifier()) {
        if (!qualifiers(ctx, tokens, result.cv))
          return {};
        continue;
      } else if (w.is("signed")) {
        if (sg)
          return {};
        sg = true;
      } else if (w.is("unsigned")) {
        if (us)
          return {};
        us = true;
      } else if (w.is("long")) {
        ++longs;
      } else if (w.is("short")) {
        ++shorts;
      } else if (auto integer = ctx.types.sized_integer(w.text)) {
        if (base)
          return {};
        base = integer;
        sized = true;
      } else if (w.is("char") || w.is("int") || w.is("double")) {
        if (base)
          return {};
        base = ctx.types.builtins.at(w.text);
      } else {
        break;
      }
      tokens = tokens.subspan(1);
    }
    if (!base)
      base = ctx.types[K::Int];
    if ((us && sg) || longs > 2 || shorts > 1 || (longs && shorts) ||
        (sized && (longs || shorts)))
      return {};
    if (sg || us || longs || shorts) {
      if (base->k == K::Double && longs == 1 && !us && !sg && !shorts)
        base = ctx.types[K::LongDouble];
      else if (base->k == K::Char && !longs && !shorts)
        base = ctx.types[us ? K::UChar : K::SChar];
      else if (sized)
        base = us ? ctx.types.unsigned_of(base) : base;
      else if (base->k == K::Int) {
        base = ctx.types[longs == 2 ? K::LLong
                         : longs    ? K::Long
                         : shorts   ? K::Short
                                    : K::Int];
        if (us)
          base = ctx.types.unsigned_of(base);
      } else
        return {};
    }
    result.fixed = base;
  } else if (auto it = ctx.types.builtins.find(leaf.text);
             it != ctx.types.builtins.end() && !it->second->placeholder()) {
    result.fixed = it->second;
    tokens = tokens.subspan(1);
  } else {
    result.nested = TemplateMatch::nested_application(ctx, def, tokens, depth,
                                                      expansion, names);
    if (!result.nested) {
      result.fixed = TemplateMatch::fixed_named_type(ctx, def, tokens, names);
      if (!result.fixed)
        return {};
    }
  }
  if (!result.fixed) {
    while (tokens.size() >= 2 && tokens[0].is("::") && tokens[1].id() &&
           !keyword(tokens[1].text)) {
      result.member_path.push_back(tokens[1].text);
      tokens = tokens.subspan(2);
    }
  }
  if (has_typename && result.member_path.empty())
    return {};
  if (!result.member_path.empty() && !tokens.empty() && tokens.front().is("<"))
    return {};
  if (!qualifiers(ctx, tokens, result.cv))
    return {};
  if (alias) {
    // Apply use-site qualifiers to the aliased type, before adding
    // declarator operators. Preserve the defining parameter positions.
    auto base = *alias;
    if (!result.member_path.empty()) {
      if (base.fixed || !base.layers.empty() || base.cv != Cv{})
        return {};
      base.member_path.insert(base.member_path.end(),
                              result.member_path.begin(),
                              result.member_path.end());
    }
    append(base, result);
    result = std::move(base);
    result.loc = leaf.loc;
  }
  if (specifiers)
    *specifiers = result;
  return declarator(ctx, def, std::move(result), tokens, expansion, names);
}

// [dcl.decl.general] A comma-separated declaration shares only its
// specifiers. Each declarator contributes its own pointer and array layers.
std::optional<DependentType>
DependentType::declarator(Context &ctx, const Template &def,
                          DependentType specifiers,
                          std::span<const Token> tokens,
                          PackExpansion *expansion, const ValueScope *names) {
  DependentType result;
  auto pointer = [&](vector<Layer> &layers) {
    auto &op = tokens.front();
    tokens = tokens.subspan(1);
    if (op.is("*")) {
      auto &layer = layers.emplace_back(Layer{K::Ptr, op.loc});
      return qualifiers(ctx, tokens, layer.cv);
    }
    if (!op.is("&") && !op.is("&&"))
      return false;
    layers.push_back({op.is("&") ? K::Ref : K::RRef, op.loc});
    return true;
  };
  while (!tokens.empty() && !tokens.front().is("(") &&
         !tokens.front().is("[")) {
    if (!pointer(result.layers))
      return {};
    if (result.layers.back().kind != K::Ptr && !tokens.empty())
      return {};
  }
  vector<Layer> inner;
  if (!tokens.empty() && tokens.front().is("(")) {
    tokens = tokens.subspan(1);
    while (!tokens.empty() && !tokens.front().is(")")) {
      if ((!inner.empty() && inner.back().kind != K::Ptr) || !pointer(inner))
        return {};
    }
    if (inner.empty() || tokens.size() < 2 || !tokens[1].is("["))
      return {};
    tokens = tokens.subspan(1);
  }
  // Bounds are written outermost first. Form the element type first
  // and apply a parenthesized pointer or reference to the whole array.
  vector<Layer> bounds;
  while (!tokens.empty()) {
    if (!tokens.front().is("["))
      return {};
    auto loc = tokens.front().loc;
    tokens = tokens.subspan(1);
    auto close = std::ranges::find(tokens, "]", &Token::text);
    if (close == tokens.end())
      return {};
    Layer layer{K::Array, loc};
    if (close != tokens.begin()) {
      layer.bound = DependentValue::parse(
          ctx, def, tokens.first(close - tokens.begin()), ValueForm::Expression,
          operand_scope(names, expansion));
      if (!layer.bound)
        return {};
    } else if (!bounds.empty())
      return {};
    bounds.push_back(std::move(layer));
    tokens = tokens.subspan(size_t(close - tokens.begin()) + 1);
  }
  result.layers.insert(result.layers.end(), bounds.rbegin(), bounds.rend());
  result.layers.insert(result.layers.end(), inner.begin(), inner.end());
  append(specifiers, result);
  return specifiers;
}

// [temp.local] After the base-clause a non-dependent base can hide a
// template parameter. Use ordinary class lookup only when such a base
// participates. An explicit positional argument is already resolved.
Ty TemplateMatch::bound_type(Context &ctx, const Scope &scope,
                             const string &name, const Loc &loc,
                             bool as_template) {
  auto it = scope.names.find(name);
  if (it == scope.names.end())
    return nullptr;
  if (!scope.parameter_owner)
    return it->second;
  Parser lookup(ctx, {});
  lookup.owner = scope.parameter_owner;
  lookup.scopes.back() = scope;
  return lookup.lookup_type(name, as_template, &loc);
}

Result<Ty> TemplateMatch::member_type(Context &ctx, Ty owner,
                                      const string &name, const Loc &loc,
                                      const Parser *access) {
  if (!owner || !owner->object())
    return failure("cannot resolve member type '" + name +
                       "' on non-class type",
                   "E.lookup.type", loc);
  Parser(ctx, {}).complete_class(owner, loc);
  Ty found = nullptr;
  Record *declaring = nullptr;
  // [class.member.lookup] A non-type declaration also stops lookup
  // along its path. Merge only after collecting every path, so a
  // later declaration can dominate a shared virtual base.
  vector<Record *> queue{owner->record};
  std::unordered_set<Record *> visited{owner->record};
  vector<std::pair<Record *, Ty>> candidates;
  for (size_t i = 0; i < queue.size(); ++i) {
    auto cur = queue[i];
    auto key = cur->name + "::" + name;
    auto it = ctx.names.find(key);
    auto field = cur->field(name);
    if (it != ctx.names.end() || (field && !field->is_base) ||
        ctx.globals.contains(key) || ctx.overloads.contains(key) ||
        ctx.generic.contains(key)) {
      candidates.emplace_back(cur,
                              it == ctx.names.end() ? nullptr : it->second);
      continue;
    }
    for (auto base : cur->bases)
      if (base->type && base->type->object() &&
          visited.insert(base->type->record).second)
        queue.push_back(base->type->record);
  }
  for (auto [cur, type] : candidates) {
    if (candidates.size() > 1 && owner->record->offset_to(cur, false) >= 0 &&
        std::ranges::any_of(candidates, [&](auto &other) {
          auto delta = other.first->offset_to(cur, false);
          return other.first != cur && delta >= 0 &&
                 other.first->virtual_at(delta);
        }))
      continue;
    if (declaring && found != type)
      return failure("ambiguous member type '" + name + "' in '" + owner->name +
                         "'",
                     "E.lookup.ambiguous", loc);
    found = type;
    declaring = cur;
  }
  if (!found)
    return failure("no member type named '" + name + "' in '" + owner->name +
                       "'",
                   "E.lookup.type", loc);
  if (!(access &&
        (access->specialization_declarator || access->unrelated_access))) {
    Parser default_access(ctx, {});
    const Parser &checker = access ? *access : default_access;
    auto full = declaring->name + "::" + name;
    Record *acc_declaring = declaring;
    Access member_acc = Access::Public;
    if (auto it = ctx.type_access.find(full); it != ctx.type_access.end()) {
      acc_declaring = it->second.first;
      member_acc = it->second.second;
    }
    // Resolve using-declarations and protected friendship in the same
    // naming class as non-dependent lookup. Keep failures substitutable.
    try {
      checker.require_access(acc_declaring, member_acc, full, loc, nullptr,
                             owner->record);
    } catch (const Error &error) {
      if (error.code == "E.member.access")
        return std::unexpected(error);
      throw;
    }
  }
  return found;
}

// [dcl.array] Forming the type in a dependent alias does not require
// a complete element. Check the bound and invalid element categories
// here, leaving layout and class instantiation to the point of use.
Result<Ty> TemplateMatch::form_array(Context &ctx, Ty element, Expr bound,
                                     const Loc &loc, bool field) {
  int count = 0;
  if (bound) {
    auto value = try_constant(ctx, bound);
    if (!value || value->bits > INT_MAX ||
        (!value->bits && !(field && ctx.opt.ms_extensions)) ||
        (ir::sign(bound->type->ir_type()) && int64_t(value->bits) < 0))
      return failure("array bound must be positive and representable",
                     "E.type.array", loc);
    count = int(value->bits);
  }
  try {
    return ctx.types.array(element, count, loc);
  } catch (const Error &e) {
    if (e.code == "E.type.array")
      return std::unexpected(e);
    throw;
  }
}

namespace {
// For redeclarations, compare the resulting declarator after replacing each
// alias by its selected argument. This does not discharge any substitution
// obligations held by the original tree.
void append(DependentType &base, const DependentType &outer) {
  auto last = base.layers.size();
  while (last && base.layers[last - 1].kind == K::Array)
    --last;
  auto &cv = last ? base.layers[last - 1].cv : base.cv;
  if (!last || base.layers[last - 1].kind == K::Ptr) {
    cv.constant |= outer.cv.constant;
    cv.vol |= outer.cv.vol;
    cv.unaligned |= outer.cv.unaligned;
  }
  auto ref = [](K kind) { return kind == K::Ref || kind == K::RRef; };
  for (const auto &layer : outer.layers) {
    if (ref(layer.kind) && !base.layers.empty() &&
        ref(base.layers.back().kind)) {
      if (layer.kind == K::Ref)
        base.layers.back().kind = K::Ref;
    } else
      base.layers.push_back(layer);
  }
}

using PatternArgs = vector<DependentArgument>;
struct Comparison {
  Context &ctx;
  unsigned remaining = 4096;
};

// Remap a value parameter through the same argument positions as a type
// parameter. Reuse a substituted subtree even if it appears many times.
ValuePattern canonical(ValuePattern value, const PatternArgs *bindings,
                       Comparison &state) {
  if (!state.remaining)
    return {};
  --state.remaining;
  if (value->parameter) {
    if (!bindings)
      return value;
    auto i = *value->parameter;
    if (i < bindings->size())
      if (auto p = std::get_if<ValuePattern>(&(*bindings)[i]))
        return *p;
    return {};
  }
  if (value->pack_size_param || value->type_query || value->op == "cast")
    return !bindings ? value : ValuePattern{};
  if (value->type_query_param) {
    if (!bindings)
      return value;
    auto i = *value->type_query_param;
    if (i >= bindings->size())
      return {};
    auto dt = std::get_if<DependentType>(&(*bindings)[i]);
    if (!dt)
      return {};
    if (dt->parameter && dt->layers.empty() && dt->cv == DependentType::Cv{}) {
      auto result = std::make_shared<DependentValue>(*value);
      result->type_query_param = *dt->parameter;
      return result;
    }
    if (value->op != "sizeof" && value->op != "alignof")
      return {};
    if (dt->fixed && dt->layers.empty()) {
      Ty t = dt->fixed;
      if (t->ref())
        t = t->elem;
      if (t->incomplete())
        return {};
      auto result = std::make_shared<DependentValue>(*value);
      result->literal_kind = state.ctx.types.size_type()->k;
      result->literal = value->op == "sizeof" ? t->size() : t->align();
      result->op.clear();
      result->type_query_param.reset();
      return result;
    }
    return {};
  }
  if (!value->left)
    return value;
  auto result = std::make_shared<DependentValue>(*value);
  result->left = canonical(value->left, bindings, state);
  if (!result->left)
    return {};
  if (value->right) {
    result->right = canonical(value->right, bindings, state);
    if (!result->right)
      return {};
  }
  // [temp.type] Fixed operands may arise after remapping an alias.
  // Fold from the leaves so shared argument graphs stay bounded.
  auto number = [](const ValuePattern &p) {
    return !p || (p->op.empty() && !p->parameter && !p->type_query_param &&
                  !p->type_query && !p->pack_size_param && !p->left);
  };
  if (number(result->left) && number(result->right)) {
    auto formed = result->substitute(state.ctx, {}, {});
    if (!formed)
      return {};
    auto c = try_constant(state.ctx, *formed);
    if (!c || !(*formed)->type || !(*formed)->type->plain->integral())
      return {};
    result->literal_kind = (*formed)->type->plain->k;
    result->literal = c->bits;
    result->op.clear();
    result->left.reset();
    result->right.reset();
  }
  return result;
}

std::optional<DependentType> canonical(const DependentType &type,
                                       const PatternArgs *bindings,
                                       Comparison &state, unsigned depth = 0) {
  if (!state.remaining || depth >= 96)
    return {};
  --state.remaining;
  DependentType result;
  if (type.nested) {
    const auto &call = *type.nested;
    PatternArgs args;
    for (size_t i = 0; i < call.arity(); ++i) {
      auto source = i < call.arguments.size() ? bindings : &args;
      if (auto expr = call.value_argument(i)) {
        auto value = canonical(expr, source, state);
        if (!value)
          return {};
        args.emplace_back(std::move(value));
      } else {
        auto value = canonical(call.type_argument(i), source, state, depth + 1);
        if (!value)
          return {};
        args.emplace_back(std::move(*value));
      }
    }
    if (call.pattern->record || !call.pattern->constraint.empty() ||
        call.pattern->constraint_expr ||
        (!call.pattern->params.empty() && call.pattern->params.back().pack &&
         call.pattern->alias_type && call.pattern->alias_type->nested)) {
      auto packs = call.expansions;
      packs.resize(args.size());
      result.nested =
          std::make_shared<DependentApplication>(DependentApplication{
              call.pattern, call.loc, std::move(args), std::move(packs)});
    } else {
      auto value =
          canonical(*call.pattern->alias_type, &args, state, depth + 1);
      if (!value)
        return {};
      result = std::move(*value);
    }
  } else if (type.ttp_param) {
    if (bindings)
      return {};
    result.loc = type.loc;
    result.ttp_param = type.ttp_param;
    result.ttp_expansions = type.ttp_expansions;
    for (const auto &arg : type.ttp_args) {
      if (auto *t = std::get_if<DependentType>(&arg)) {
        auto ct = canonical(*t, bindings, state, depth + 1);
        if (!ct)
          return {};
        result.ttp_args.emplace_back(std::move(*ct));
      } else {
        auto cv = canonical(std::get<ValuePattern>(arg), bindings, state);
        if (!cv)
          return {};
        result.ttp_args.emplace_back(std::move(cv));
      }
    }
  } else if (type.decltype_expr) {
    result.loc = type.loc;
    result.decltype_expr = canonical(type.decltype_expr, bindings, state);
    if (!result.decltype_expr)
      return {};
  } else if (type.parameter && type.pack_index) {
    if (bindings)
      return {};
    result.loc = type.loc;
    result.parameter = type.parameter;
    result.pack_index = canonical(type.pack_index, bindings, state);
    if (!result.pack_index)
      return {};
  } else if (type.parameter && bindings) {
    if (*type.parameter >= bindings->size())
      return {};
    result = std::get<DependentType>((*bindings)[*type.parameter]);
  } else {
    result.loc = type.loc;
    result.parameter = type.parameter;
    result.fixed = type.fixed;
    result.self_type = type.self_type;
  }
  if (!type.member_path.empty()) {
    if (result.fixed || !result.layers.empty() ||
        result.cv != DependentType::Cv{})
      return {};
    result.member_path.insert(result.member_path.end(),
                              type.member_path.begin(), type.member_path.end());
  }
  auto outer = type;
  for (auto &layer : outer.layers)
    if (layer.bound) {
      layer.bound = canonical(layer.bound, bindings, state);
      if (!layer.bound)
        return {};
    }
  append(result, outer);
  return result;
}

// Class template arguments can share entire subtrees after substitution.
// Compare a shared pair once, even if the alias duplicates it many times.
struct Visited {
  std::unordered_map<const DependentApplication *,
                     std::unordered_set<const DependentApplication *>>
      types;
  std::unordered_map<const DependentValue *,
                     std::unordered_set<const DependentValue *>>
      values;
};
bool same(const DependentType &a, const DependentType &b, Visited &seen);
bool same(const ValuePattern &a, const ValuePattern &b, Visited &seen) {
  if (!a || !b || a == b)
    return a == b;
  if (!seen.values[a.get()].insert(b.get()).second)
    return true;
  if (bool(a->type_query) != bool(b->type_query))
    return false;
  if (a->type_query && !same(DependentValue::pattern_type(a->type_query),
                             DependentValue::pattern_type(b->type_query), seen))
    return false;
  return a->qualified_destroy == b->qualified_destroy &&
         a->parameter == b->parameter &&
         a->type_query_param == b->type_query_param &&
         a->pack_size_param == b->pack_size_param &&
         a->field_name == b->field_name && a->literal_kind == b->literal_kind &&
         a->literal == b->literal && a->op == b->op &&
         same(a->left, b->left, seen) && same(a->right, b->right, seen);
}
bool same(const DependentType &a, const DependentType &b, Visited &seen) {
  if (a.parameter != b.parameter || !same(a.pack_index, b.pack_index, seen) ||
      !same(a.decltype_expr, b.decltype_expr, seen) ||
      a.ttp_expansions != b.ttp_expansions || a.ttp_param != b.ttp_param ||
      a.ttp_args.size() != b.ttp_args.size() || a.fixed != b.fixed ||
      a.self_type != b.self_type || a.member_path != b.member_path ||
      a.cv != b.cv ||
      !std::ranges::equal(a.layers, b.layers, [&](auto &x, auto &y) {
        return x.kind == y.kind && x.cv == y.cv && same(x.bound, y.bound, seen);
      }))
    return false;
  for (size_t i = 0; i < a.ttp_args.size(); ++i) {
    auto *lt = std::get_if<DependentType>(&a.ttp_args[i]);
    auto *rt = std::get_if<DependentType>(&b.ttp_args[i]);
    if (bool(lt) != bool(rt))
      return false;
    if (lt) {
      if (!same(*lt, *rt, seen))
        return false;
    } else if (!same(std::get<ValuePattern>(a.ttp_args[i]),
                     std::get<ValuePattern>(b.ttp_args[i]), seen)) {
      return false;
    }
  }
  if (!a.nested || !b.nested)
    return !a.nested && !b.nested;
  if (a.nested->pattern != b.nested->pattern ||
      a.nested->expansions != b.nested->expansions ||
      a.nested->arguments.size() != b.nested->arguments.size())
    return false;
  if (!seen.types[a.nested.get()].insert(b.nested.get()).second)
    return true;
  for (size_t i = 0; i < a.nested->arguments.size(); ++i) {
    auto left = a.nested->value_argument(i);
    auto right = b.nested->value_argument(i);
    if (left || right) {
      if (!same(left, right, seen))
        return false;
    } else if (!same(a.nested->type_argument(i), b.nested->type_argument(i),
                     seen))
      return false;
  }
  return true;
}

struct Substitution {
  Context &ctx;
  const Template &def;
  const Scope &scope;
  Json *trace = nullptr;
  Ty self = nullptr;
  const Parser *access = nullptr;
  const ValueSubstitution *lexical = nullptr;
  Json::Array expansions;
  size_t remaining = 100000, recorded_defaults = 0;

  ValueSubstitution operand(const vector<TemplateArgument> *bindings) const {
    auto result = lexical ? *lexical : ValueSubstitution{ctx, def, scope};
    // A bound or decltype operand in a member type can name a static
    // member even when substitution was entered through a type-id.
    if (!result.owner && self && self->object())
      result.owner = self->record;
    result.bindings = bindings;
    return result;
  }

  // [temp.variadic] The active element shadows only its own packs. A
  // nested expansion can still take their full lengths from the scope.
  template <class Emit>
  Result<void> expand(const PackExpansion &packs, const Loc &loc,
                      const vector<TemplateArgument> *arguments, Emit emit) {
    if (packs.empty())
      return emit(*this, arguments);
    return operand(arguments).for_each_element(
        packs, loc, [&](const ValueSubstitution &selected) -> Result<void> {
          Substitution element{ctx,  def,    selected.scope, trace,
                               self, access, &selected};
          element.remaining = remaining;
          auto added = emit(element, selected.bindings);
          remaining = element.remaining;
          return added;
        });
  }

  Result<Ty> type(const DependentType &node,
                  const vector<TemplateArgument> *arguments, unsigned depth,
                  bool field = false) {
    Ty input = nullptr;
    if (node.deduced()) {
      input = node.placeholder == DeducedType::DecltypeAuto
                  ? ctx.types.decltype_auto
                  : ctx.types[K::Auto];
    } else if (node.self_type) {
      if (!self)
        return failure("unbound self type", "E.template", node.loc);
      input = self;
    } else if (node.nested) {
      auto result = call(*node.nested, arguments, depth);
      if (!result)
        return result;
      input = *result;
    } else if (node.ttp_param) {
      auto index = *node.ttp_param;
      Ty bound = nullptr;
      if (!arguments) {
        bound = TemplateMatch::bound_type(ctx, scope, def.params[index].name,
                                          node.loc, true);
      } else if (index < arguments->size()) {
        bound = (*arguments)[index].type;
      }
      if (!bound || !bound->deduction)
        return failure("unbound template template parameter", "E.template",
                       node.loc);
      const Template &target = *bound->deduction;
      vector<TemplateArgument> eval_args;
      eval_args.reserve(target.params.size());
      for (size_t i = 0; i < node.ttp_args.size(); ++i) {
        auto append =
            [&](Substitution &element,
                const vector<TemplateArgument> *bindings) -> Result<void> {
          if (auto *t = std::get_if<DependentType>(&node.ttp_args[i])) {
            auto res = element.type(*t, bindings, depth + 1);
            if (!res)
              return std::unexpected(res.error());
            eval_args.push_back({*res});
          } else {
            auto formed = std::get<ValuePattern>(node.ttp_args[i])
                              ->substitute(element.operand(bindings));
            if (!formed)
              return std::unexpected(formed.error());
            auto value = template_value(ctx, *formed);
            eval_args.push_back({value.expression->type, value.expression});
          }
          return {};
        };
        auto added =
            expand(node.ttp_expansions[i], node.loc, arguments, append);
        if (!added)
          return std::unexpected(added.error());
      }
      if (!target.record && !target.alias)
        return failure("expected a class or alias template", "E.template",
                       node.loc);
      auto &param = def.params[index];
      auto &head = *param.template_params;
      bool bind_head = param.template_constraint_expr ||
                       std::ranges::any_of(head, [](auto &p) {
                         return !p.type || p.template_params || p.has_default();
                       });
      auto res =
          TemplateMatch::apply_type(ctx, target, eval_args, node.loc,
                                    bind_head ? &param : nullptr, &scope);
      if (!res)
        return res;
      input = *res;
    } else if (node.decltype_expr) {
      auto value = operand(arguments);
      value.unevaluated = true;
      if (!lexical) {
        value.owner = access
                          ? access->access_owner()
                          : (def.friend_class ? def.friend_class : def.owner);
        value.enclosing_function = access ? access->access_function() : nullptr;
      }
      auto expr_res = node.decltype_expr->substitute(value);
      if (!expr_res)
        return std::unexpected(expr_res.error());
      auto dt = ctx.types.decltype_of(*expr_res, node.loc);
      if (!dt)
        return dt;
      input = *dt;
    } else if (node.parameter && node.pack_index) {
      auto index = *node.parameter;
      auto pit = scope.packs.find(def.params[index].name);
      if (pit == scope.packs.end())
        return failure("unbound parameter pack", "E.template.pack", node.loc);
      auto idx_res = node.pack_index->substitute(operand(arguments));
      if (!idx_res)
        return std::unexpected(idx_res.error());
      auto pos = Parser::checked_pack_index(
          ctx, *idx_res, pit->second.names.size(), node.loc, access);
      if (!pos)
        return std::unexpected(pos.error());
      auto nit = scope.names.find(pit->second.names[*pos]);
      if (nit == scope.names.end() || !nit->second)
        return failure("unbound type pack element", "E.template.pack",
                       node.loc);
      input = nit->second;
    } else if (node.parameter) {
      auto index = *node.parameter;
      if (!arguments) {
        input = TemplateMatch::bound_type(
            ctx, scope, def.params[index].name, node.loc,
            bool(def.params[index].template_params));
      } else if (index < arguments->size())
        input = (*arguments)[index].type;
    }
    auto t = node.fixed ? node.fixed : input;
    if (!t)
      return failure("unbound template type parameter", "E.template", node.loc);
    for (const auto &mem : node.member_path) {
      auto next = TemplateMatch::member_type(ctx, t, mem, node.loc, access);
      if (!next)
        return next;
      t = *next;
    }
    t = ctx.types.qualify(t, node.cv.constant, node.cv.vol, node.cv.unaligned);
    for (auto &layer : node.layers) {
      if (layer.kind == K::Array) {
        Expr bound = nullptr;
        if (layer.bound) {
          auto formed = layer.bound->substitute(operand(arguments));
          if (!formed)
            return std::unexpected(formed.error());
          bound = *formed;
        }
        auto array = TemplateMatch::form_array(
            ctx, t, bound, layer.loc, field && &layer == &node.layers.back());
        if (!array)
          return array;
        t = *array;
        continue;
      }
      auto formed = ctx.types.indirect(t, layer.kind, layer.loc);
      if (!formed)
        return formed;
      t = ctx.types.qualify(*formed, layer.cv.constant, layer.cv.vol,
                            layer.cv.unaligned);
    }
    return t;
  }

  Result<TemplateArgument> argument(const DependentApplication &use,
                                    size_t index,
                                    const vector<TemplateArgument> *bindings,
                                    const vector<TemplateArgument> &earlier,
                                    unsigned depth) {
    if (auto expr = use.value_argument(index)) {
      auto formed = expr->substitute(operand(bindings));
      if (!formed)
        return std::unexpected(formed.error());
      // Even an alias discarding this parameter needs a valid constant.
      // Fold once before a later default duplicates the argument.
      try {
        auto &param =
            use.pattern
                ->params[std::min(index, use.pattern->params.size() - 1)];
        auto type = param.value_type;
        if (param.value_pattern) {
          auto declared = param.value_pattern->substitute(
              ctx, *use.pattern, {}, nullptr, nullptr, &earlier);
          if (!declared)
            return std::unexpected(declared.error());
          type = *declared;
          if (type->array() || type->k == K::Fn)
            type = ctx.types.decay(type);
        }
        auto initialized =
            type ? TemplateMatch::convert_value(ctx, type, *formed) : *formed;
        bool reference = type && type->ref();
        if (reference) {
          if (!initialized->lvalue)
            fail(initialized->loc,
                 "template reference requires an lvalue with static storage",
                 "E.template.address");
          if (initialized->bit_field())
            fail(initialized->loc, "cannot take the address of a bit-field",
                 "E.bitfield.address");
          auto addr =
              ctx.make(N::Address, initialized->loc,
                       ctx.types.ptr(initialized->type), {initialized}, "&");
          auto value = template_value(ctx, addr);
          value.expression->type = ctx.types.ptr(type->elem);
          auto expr = ctx.make(N::Deref, initialized->loc, type->elem,
                               {value.expression}, "*");
          expr->lvalue = true;
          return TemplateArgument{type, expr};
        }
        auto value = template_value(ctx, initialized);
        return TemplateArgument{value.expression->type, value.expression};
      } catch (const Error &error) {
        if (error.code == "E.constexpr" || invalid_signature(error))
          return std::unexpected(error);
        throw;
      }
    }
    auto formed = type(use.type_argument(index), bindings, depth);
    if (!formed)
      return std::unexpected(formed.error());
    return TemplateArgument{*formed};
  }

  Result<Ty> call(const DependentApplication &use,
                  const vector<TemplateArgument> *bindings, unsigned depth) {
    if (!remaining || depth >= 96)
      fail(use.loc, "template substitution limit exceeded", "E.template");
    --remaining;
    if (use.pattern->owner && !(access && access->access_exempt())) {
      Parser default_access(ctx, {});
      const Parser &checker = access ? *access : default_access;
      if (!checker.permits_member(use.pattern->owner, use.pattern->access))
        return failure("'" + use.pattern->name + "' is a " +
                           string(access_name(use.pattern->access)) +
                           " member of '" + use.pattern->owner->name + "'",
                       "E.member.access", use.loc);
    }
    Parser pattern_access(ctx, {});
    pattern_access.set_access_context(*use.pattern,
                                      access && access->ignores_access());
    size_t entry = expansions.size();
    if (trace && entry < 64)
      expansions.emplace_back(
          Json{{use.pattern->record ? "class" : "alias", use.pattern->name},
               {"definition", use.pattern->loc.json()},
               {"location", use.loc.json()},
               {"arguments", int(use.arguments.size())}});
    else if (trace)
      (*trace)["expansions_truncated"] = true;
    // A nested template head owns the scope for its defaults, including
    // applications of its template parameters. Bind it before substituting
    // the alias body. A variadic alias likewise needs its own pack scope.
    bool bind_head = std::ranges::any_of(use.pattern->params, [](auto &p) {
      return bool(p.template_params) || p.pack;
    });
    size_t count = bind_head ? use.arguments.size() : use.arity();
    vector<TemplateArgument> values;
    values.reserve(count);
    Json::Array defaults;
    for (size_t i = 0; i < count; ++i) {
      if (i < use.expansions.size() && !use.expansions[i].empty()) {
        auto append =
            [&](Substitution &element,
                const vector<TemplateArgument> *selected) -> Result<void> {
          auto value = element.argument(use, i, selected, values, depth + 1);
          if (!value)
            return std::unexpected(value.error());
          values.push_back(*value);
          return {};
        };
        auto added = expand(use.expansions[i], use.loc, bindings, append);
        if (!added)
          return std::unexpected(added.error());
        continue;
      }
      bool omitted = i >= use.arguments.size();
      auto saved_access = access;
      if (omitted)
        access = &pattern_access;
      auto value =
          argument(use, i, omitted ? &values : bindings, values, depth + 1);
      access = saved_access;
      if (omitted && trace && entry < expansions.size()) {
        if (recorded_defaults < 64) {
          ++recorded_defaults;
          auto expr = use.value_argument(i);
          auto &site = expr ? expr->loc : use.type_argument(i).loc;
          Json item{{"position", int(i + 1)}, {"location", site.json()}};
          if (!value)
            item["failed"] = true;
          else if (value->value) {
            auto t = value->value->type->plain;
            item["value"] = t->k == K::Bool
                                ? string(value->value->bits ? "true" : "false")
                            : ir::sign(t->ir_type())
                                ? to_string(int64_t(value->value->bits))
                                : to_string(value->value->bits);
          } else
            item["type"] = value->type->name;
          defaults.push_back(std::move(item));
        } else
          (*trace)["defaults_truncated"] = true;
        if (!defaults.empty() && (!value || i + 1 == use.arity()))
          expansions[entry]["defaults"] = std::move(defaults);
      }
      if (!value)
        return std::unexpected(value.error());
      values.push_back(*value);
    }
    if (bind_head) {
      vector<TemplateDefault> omitted;
      auto value = TemplateMatch::apply_type(ctx, *use.pattern, values, use.loc,
                                             nullptr, nullptr, &omitted);
      if (value && trace && entry < expansions.size()) {
        expansions[entry]["type"] = (*value)->name;
        for (auto &item : omitted) {
          if (recorded_defaults >= 64) {
            (*trace)["defaults_truncated"] = true;
            break;
          }
          ++recorded_defaults;
          auto &param = use.pattern->params[item.position];
          defaults.emplace_back(
              Json{{"position", int(item.position + 1)},
                   {"location", param.default_site().json()},
                   {param.type ? "type" : "value", item.identity}});
        }
        if (!defaults.empty())
          expansions[entry]["defaults"] = std::move(defaults);
      }
      if (value && use.template_site && !omitted.empty())
        DefinitionIndex::remember_template_id(ctx, use.template_site, use.loc,
                                              *use.pattern, std::move(omitted));
      return value;
    }
    if (!use.pattern->record &&
        (!use.pattern->constraint.empty() || use.pattern->constraint_expr)) {
      Parser binding(ctx, {});
      auto checked =
          TemplateMatch::bind_resolved(binding, *use.pattern, values, use.loc);
      if (!checked)
        return std::unexpected(checked.error());
    }
    Result<Ty> value = nullptr;
    if (use.pattern->record) {
      value = TemplateMatch::apply_type(ctx, *use.pattern, values, use.loc);
    } else {
      auto saved_access = access;
      access = &pattern_access;
      value = type(*use.pattern->alias_type, &values, depth + 1);
      access = saved_access;
    }
    if (value && use.template_site && use.arguments.size() < values.size()) {
      // The typed path passes a full argument list to apply_type. Keep
      // the omitted suffix here, including defaults erased by an alias.
      vector<TemplateDefault> omitted;
      for (size_t i = use.arguments.size(); i < values.size(); ++i) {
        auto arg = values[i];
        // This subset folds every value to an int constant in argument().
        auto key = arg.value ? to_string(arg.value->bits) : arg.type->name;
        omitted.push_back({i, arg, std::move(key), arg.type->unit_local});
      }
      DefinitionIndex::remember_template_id(ctx, use.template_site, use.loc,
                                            *use.pattern, std::move(omitted));
    }
    if (value && trace && entry < expansions.size())
      expansions[entry]["type"] = (*value)->name;
    return value;
  }
};
} // namespace

Result<Ty>
DependentType::substitute(Context &ctx, const Template &def, const Scope &scope,
                          Ty self, const Parser *access,
                          const vector<TemplateArgument> *bindings) const {
  if (access)
    return Substitution{ctx, def, scope, nullptr, self, access}.type(
        *this, bindings, 0);
  Parser lexical(ctx, {});
  lexical.set_access_context(def);
  return Substitution{ctx, def, scope, nullptr, self, &lexical}.type(
      *this, bindings, 0);
}

Result<Ty> DependentType::substitute_field(Context &ctx, const Template &def,
                                           const Scope &scope, Ty self,
                                           const Parser &access) const {
  return Substitution{ctx, def, scope, nullptr, self, &access}.type(
      *this, nullptr, 0, true);
}

Result<Ty> DependentType::substitute(const ValueSubstitution &env,
                                     const Parser &access) const {
  auto owner = env.owner ? env.owner : env.scope.parameter_owner;
  return Substitution{env.ctx,
                      env.definition,
                      env.scope,
                      nullptr,
                      owner ? owner->type : nullptr,
                      &access,
                      &env}
      .type(*this, env.bindings, 0);
}

// Project only the shape needed by deduction. The unmodified application
// still checks every supplied argument, even when the alias ignores it.
std::optional<DependentType> DependentType::projection(Context &ctx,
                                                       const Template &def,
                                                       size_t arity) const {
  if (arity > def.params.size())
    return {};
  Comparison state{ctx};
  PatternArgs args;
  for (size_t i = 0; i < def.params.size(); ++i) {
    auto &param = def.params[i];
    if (param.pack || param.template_params)
      return {};
    if (!param.type) {
      if (!DependentValue::supported(param))
        return {};
      ValuePattern arg;
      if (i < arity) {
        auto position = std::make_shared<DependentValue>();
        position->loc = def.loc;
        position->parameter = i;
        arg = std::move(position);
      } else if (param.default_value)
        arg = canonical(param.default_value, &args, state);
      if (!arg)
        return {};
      args.emplace_back(std::move(arg));
    } else if (i < arity) {
      DependentType position;
      position.parameter = i;
      args.emplace_back(std::move(position));
    } else {
      if (!param.default_type)
        return {};
      auto type = canonical(*param.default_type, &args, state);
      if (!type)
        return {};
      args.emplace_back(std::move(*type));
    }
  }
  return canonical(*this, &args, state);
}

bool DependentType::equivalent(Context &ctx, const DependentType &other) const {
  Comparison state{ctx};
  auto a = canonical(*this, nullptr, state);
  auto b = canonical(other, nullptr, state);
  // A comparison that exceeds its structural budget cannot establish
  // that two declarations conflict.
  if (!a || !b)
    return true;
  Visited seen;
  return same(*a, *b, seen);
}

// [dcl.fct, temp.alias] An alias can ignore its arguments. Test its
// canonical type while template parameters still have positional identities.
// An inconclusive comparison must never make a parameter disappear.
bool TemplateMatch::fixed_void(Context &ctx, const DependentType &type) {
  if (!type.layers.empty() || !type.member_path.empty() ||
      type.cv != DependentType::Cv{})
    return false;
  if (type.fixed)
    return type.fixed == ctx.types[K::Void];
  if (!type.nested || !type.nested->pattern->alias)
    return false;
  Comparison state{ctx};
  auto resolved = canonical(type, nullptr, state);
  return resolved && resolved->fixed == ctx.types[K::Void] &&
         resolved->cv == DependentType::Cv{} && resolved->layers.empty() &&
         resolved->member_path.empty();
}

size_t DependentApplication::arity() const {
  auto count = pattern->params.size();
  if (count && pattern->params.back().pack)
    --count;
  return std::max(count, arguments.size());
}

const DependentType &DependentApplication::type_argument(size_t index) const {
  if (index < arguments.size())
    return std::get<DependentType>(arguments[index]);
  // resolved_arguments validated every omitted argument at the use site.
  return *pattern->params[index].default_type;
}

ValuePattern DependentApplication::value_argument(size_t index) const {
  if (index >= arguments.size())
    return pattern->params[index].default_value;
  if (auto value = std::get_if<ValuePattern>(&arguments[index]))
    return *value;
  return {};
}

std::optional<DependentApplication>
DependentApplication::bind(Context &ctx, const Template &def,
                           const Template &alias, Loc loc,
                           const vector<Tokens> &args, unsigned depth,
                           PackExpansion *expansion, const ValueScope *names) {
  if ((!alias.record && !alias.alias_type) ||
      !TemplateMatch::resolved_arguments(alias, args.size()))
    return {};
  DependentApplication result{&alias, std::move(loc)};
  for (auto &written : args) {
    auto index = std::min(result.arguments.size(), alias.params.size() - 1);
    const auto &param = alias.params[index];
    std::span<const Token> arg = written;
    if (arg.empty())
      return {};
    bool expand = arg.size() > 1 && arg.back().is("...");
    if (expand && (!param.pack || param.template_params))
      return {};
    if (expand)
      arg = arg.first(arg.size() - 1);
    auto &packs = result.expansions.emplace_back();
    auto active = expand ? &packs : expansion;
    if (param.type) {
      auto type = param.template_params
                      ? TemplateMatch::template_reference(ctx, def, param, arg,
                                                          def.params.size())
                      : DependentType::parse(ctx, def, arg, depth, {}, active,
                                             false, names);
      if (!type)
        return {};
      result.arguments.emplace_back(std::move(*type));
    } else {
      auto value = DependentValue::parse(ctx, def, arg, ValueForm::Expression,
                                         operand_scope(names, active));
      if (!value)
        return {};
      result.arguments.emplace_back(std::move(value));
    }
    if (expand && packs.empty())
      return {};
  }
  return result;
}

Result<Ty> DependentApplication::substitute(Context &ctx, const Template &def,
                                            const Scope &scope, Json *trace,
                                            const Parser *access) const {
  Parser lexical(ctx, {});
  if (!access) {
    lexical.set_access_context(def);
    access = &lexical;
  }
  Substitution substitution{ctx, def, scope, trace, nullptr, access};
  auto result = substitution.call(*this, nullptr, 0);
  if (trace &&
      (substitution.expansions.size() > 1 || substitution.recorded_defaults))
    (*trace)["expansions"] = std::move(substitution.expansions);
  return result;
}
} // namespace cf::front
