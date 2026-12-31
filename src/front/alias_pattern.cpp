#include "front/function_pattern.hpp"
#include "front/match.hpp"
#include <algorithm>

namespace cf::front {
namespace {
// The matcher needs just the declarator shape. Preserve a single
// parameter as deducible. Compound expressions are non-deduced contexts
// and must keep their grouping for delayed comparisons. Limit the size
// of the projection when a chain of aliases duplicates a shared node.
bool project_bound(Tokens &result, const DependentValue &value,
                   const vector<Tokens> &args, unsigned &budget) {
  if (!budget)
    return false;
  --budget;
  auto punct = [&](string op) {
    result.push_back({Kind::Punct, std::move(op), value.loc});
  };
  if (!value.field_name.empty() || value.type_query_param || value.type_query ||
      value.pack_size_param || value.op == "cast" ||
      (!value.left && !value.op.empty()))
    return false;
  if (value.parameter) {
    if (*value.parameter >= args.size())
      return false;
    auto &arg = args[*value.parameter];
    if (arg.empty() || arg.size() > budget)
      return false;
    budget -= unsigned(arg.size());
    if (arg.size() > 1)
      punct("(");
    result.insert(result.end(), arg.begin(), arg.end());
    if (arg.size() > 1)
      punct(")");
  } else if (!value.left) {
    auto kind = value.literal_kind;
    if (kind == K::Bool) {
      result.push_back({Kind::Id, value.literal ? "true" : "false", value.loc});
    } else if (kind == K::Null) {
      result.push_back({Kind::Id, "nullptr", value.loc});
    } else if (DependentValue::real_kind(kind) || kind == K::Enum) {
      return false;
    } else if (DependentValue::signed_kind(kind)) {
      int64_t n = int64_t(value.literal);
      uint64_t mag = n < 0 ? uint64_t(0) - uint64_t(n) : uint64_t(n);
      if (n < 0)
        punct("-");
      string suffix = kind == K::Long ? "L" : kind == K::LLong ? "LL" : "";
      result.push_back({Kind::Number, to_string(mag) + suffix, value.loc});
    } else {
      string suffix = kind == K::ULong    ? "UL"
                      : kind == K::ULLong ? "ULL"
                      : kind == K::UInt   ? "U"
                                          : "";
      result.push_back(
          {Kind::Number, to_string(value.literal) + suffix, value.loc});
    }
  } else {
    punct("(");
    if (!value.right)
      punct(value.op);
    if (!project_bound(result, *value.left, args, budget))
      return false;
    if (value.right) {
      punct(value.op);
      if (!project_bound(result, *value.right, args, budget))
        return false;
    }
    punct(")");
  }
  return true;
}

struct ProjectionPack {
  size_t index;
  std::span<const Tokens> elements;
};

// Leave dependent arguments in the caller's scope, even when the alias
// itself arrived in a declaration table with no source tokens.
std::optional<Tokens> project_type(const DependentType &type,
                                   const vector<Tokens> &args, unsigned &budget,
                                   const DependentClass::Field *field = nullptr,
                                   const ProjectionPack *pack = nullptr) {
  if (!budget || type.layers.size() >= budget)
    return {};
  budget -= unsigned(type.layers.size()) + 1;
  auto pattern = &type;
  if (pattern->decltype_expr || pattern->ttp_param || pattern->pack_index)
    return {};
  Tokens result;
  if (pattern->parameter) {
    auto &part = args.at(*pattern->parameter);
    if (part.empty() || part.size() > budget)
      return {};
    budget -= unsigned(part.size());
    result = part;
  } else if (pattern->nested) {
    auto &call = *pattern->nested;
    result.push_back({Kind::Id, "::" + call.pattern->name, call.loc});
    result.push_back({Kind::Punct, "<", call.loc});
    bool first = true;
    for (size_t i = 0; i < call.arguments.size(); ++i) {
      auto append = [&](const vector<Tokens> &selected, bool expand) {
        if (!first)
          result.push_back({Kind::Punct, ",", call.loc});
        first = false;
        if (auto bound = call.value_argument(i)) {
          if (!project_bound(result, *bound, selected, budget))
            return false;
        } else {
          auto inner = project_type(call.type_argument(i), selected, budget,
                                    nullptr, pack);
          if (!inner)
            return false;
          result.insert(result.end(), inner->begin(), inner->end());
        }
        if (expand) {
          if (!budget)
            return false;
          --budget;
          result.push_back({Kind::Punct, "...", call.loc});
        }
        return true;
      };
      bool expand = i < call.expansions.size() && !call.expansions[i].empty();
      if (!expand || !pack) {
        if (!append(args, expand))
          return {};
        continue;
      }
      // [temp.variadic] Project the whole pattern once per argument. A
      // forwarded symbolic pack keeps its ellipsis outside the pattern.
      auto &slots = call.expansions[i].slots;
      if (slots.size() != 1 || slots.front().method ||
          slots.front().index != pack->index)
        return {};
      auto selected = args;
      for (auto &part : pack->elements) {
        bool symbolic = !part.empty() && part.back().is("...");
        auto &item = selected[pack->index];
        item = part;
        if (symbolic)
          item.pop_back();
        if (item.empty() || !append(selected, symbolic))
          return {};
      }
    }
    result.push_back({Kind::Punct, ">", call.loc});
  } else if (auto fixed = pattern->fixed) {
    if (!fixed->object() && fixed->name.contains(' ')) {
      size_t start = 0;
      while (start < fixed->name.size()) {
        auto space = fixed->name.find(' ', start);
        auto word = space == string::npos
                        ? fixed->name.substr(start)
                        : fixed->name.substr(start, space - start);
        if (start && !budget--)
          return {};
        result.push_back({Kind::Id, std::move(word), pattern->loc});
        if (space == string::npos)
          break;
        start = space + 1;
      }
    } else {
      result.push_back({Kind::Id,
                        fixed->object() ? "::" + fixed->name : fixed->name,
                        pattern->loc});
    }
  } else
    return {};
  if (!pattern->member_path.empty()) {
    if (pattern->member_path.size() * 2 + 1 > budget)
      return {};
    budget -= unsigned(pattern->member_path.size() * 2 + 1);
    result.insert(result.begin(), {Kind::Id, "typename", pattern->loc});
    for (const auto &mem : pattern->member_path) {
      result.push_back({Kind::Punct, "::", pattern->loc});
      result.push_back({Kind::Id, mem, pattern->loc});
    }
  }
  auto qualify = [&](DependentType::Cv cv, const Loc &loc) {
    if (!result.empty() && (result.back().is("&") || result.back().is("&&")))
      return;
    if (cv.constant)
      result.push_back({Kind::Id, "const", loc});
    if (cv.vol)
      result.push_back({Kind::Id, "volatile", loc});
    if (cv.unaligned)
      result.push_back({Kind::Id, "__unaligned", loc});
  };
  qualify(pattern->cv, pattern->loc);
  Tokens dimensions;
  for (size_t i = 0; i < pattern->layers.size(); ++i) {
    auto &layer = pattern->layers[i];
    if (layer.kind == K::Array) {
      if (!dimensions.empty())
        return {};
      auto first = i;
      while (i + 1 < pattern->layers.size() &&
             pattern->layers[i + 1].kind == K::Array)
        ++i;
      for (auto j = i + 1; j > first; --j) {
        auto &dim = pattern->layers[j - 1];
        dimensions.push_back({Kind::Punct, "[", dim.loc});
        if (dim.bound && !project_bound(dimensions, *dim.bound, args, budget))
          return {};
        dimensions.push_back({Kind::Punct, "]", dim.loc});
      }
      if (i + 1 < pattern->layers.size())
        result.push_back({Kind::Punct, "(", layer.loc});
      continue;
    }
    if (layer.kind != K::Ptr && !result.empty() &&
        (result.back().is("&") || result.back().is("&&"))) {
      if (layer.kind == K::Ref)
        result.back().text = "&";
      continue;
    }
    auto op = layer.kind == K::Ptr ? "*" : layer.kind == K::Ref ? "&" : "&&";
    result.push_back({Kind::Punct, op, layer.loc});
    qualify(layer.cv, layer.loc);
  }
  if (field)
    result.push_back({Kind::Id, field->name, field->loc});
  if (!dimensions.empty()) {
    if (pattern->layers.back().kind != K::Array)
      result.push_back({Kind::Punct, ")", pattern->loc});
    result.insert(result.end(), dimensions.begin(), dimensions.end());
  }
  return result;
}

// In Row<T,N> &a, the reference binds outside the array. Put the
// declarator before the bounds so ordinary parameter adjustment, partial
// ordering and deduction all see T (&a)[N].
void compose(Tokens &type, std::span<const Token> prefix,
             std::span<const Token> tail) {
  if (type.back().is("]")) {
    auto dims = std::ranges::find(type, "[", &Token::text);
    auto loc = type.back().loc;
    Tokens suffix;
    auto rest = tail.begin();
    for (; rest != tail.end() && !rest->is("="); ++rest)
      suffix.push_back(*rest);
    if (dims != type.end() && dims != type.begin() && (dims - 1)->is(")")) {
      type.insert(dims - 1, suffix.begin(), suffix.end());
    } else {
      Tokens decl;
      for (auto &t : prefix)
        if (!t.is("typename"))
          decl.push_back(t);
      auto pointer = [](const Token &t) {
        return t.is("*") || t.is("&") || t.is("&&");
      };
      bool indirect = std::ranges::any_of(suffix, pointer);
      if (indirect)
        decl.push_back({Kind::Punct, "(", loc});
      decl.insert(decl.end(), suffix.begin(), suffix.end());
      if (indirect)
        decl.push_back({Kind::Punct, ")", loc});
      type.insert(dims, decl.begin(), decl.end());
    }
    type.insert(type.end(), rest, tail.end());
    return;
  }
  // [temp.alias, dcl.fct] A declarator outside a function alias
  // belongs before its parameter list. In particular F<T>& denotes
  // a reference to the function, not a ref-qualified member function.
  if (!tail.empty() || !prefix.empty()) {
    auto fn = FunctionPattern::parse(type);
    if (fn && fn->result.size() < type.size() &&
        type[fn->result.size()].is("(")) {
      auto pos = type.begin() + fn->result.size();
      auto loc = pos->loc;
      auto end = std::ranges::find(tail, "=", &Token::text);
      Tokens decl;
      if (fn->indirection == K::Void) {
        auto begin = tail.begin();
        while (begin != end && (begin->is("const") || begin->is("volatile")))
          ++begin;
        if (begin != end) {
          decl.push_back({Kind::Punct, "(", loc});
          // A parameter declared as a bare function adjusts to a pointer.
          if (begin + 1 == end && begin->id())
            decl.push_back({Kind::Punct, "*", loc});
          decl.insert(decl.end(), begin, end);
          decl.push_back({Kind::Punct, ")", loc});
        }
      } else {
        pos = std::find_if(pos, type.end(), [](auto &t) { return t.is(")"); });
        if (fn->indirection == K::Ptr || fn->indirection == K::Member)
          for (auto &t : prefix)
            if (!t.is("typename"))
              decl.push_back(t);
        decl.insert(decl.end(), tail.begin(), end);
      }
      type.insert(pos, decl.begin(), decl.end());
      type.insert(type.end(), end, tail.end());
      return;
    }
  }
  type.insert(type.begin(), prefix.begin(), prefix.end());
  type.insert(type.end(), tail.begin(), tail.end());
}

// [temp.alias] The type-id of an alias, not the alias name, supplies
// the pattern. Preserve the enclosing function's still-dependent tokens.
// A forwarded pack may itself be a single unexpanded argument pack.
std::optional<Tokens> substitute_alias(Context &ctx, const Template &alias,
                                       const vector<Tokens> &args) {
  if (alias.alias_type) {
    // Project from the bound declaration even if an imported alias has no
    // token body. Keep its trailing pack as a single positional slot.
    if (!alias.params.empty() && alias.params.back().pack) {
      auto index = alias.params.size() - 1;
      if (args.size() >= index &&
          std::ranges::none_of(std::span(args).first(index), [](auto &arg) {
            return arg.empty() || arg.back().is("...");
          })) {
        vector<Tokens> bound(args.begin(), args.begin() + index);
        bound.emplace_back();
        ProjectionPack pack{index, std::span(args).subspan(index)};
        unsigned budget = 4096;
        if (auto form =
                project_type(*alias.alias_type, bound, budget, nullptr, &pack))
          return form;
      }
    }
    auto shape = alias.alias_type->projection(ctx, alias, args.size());
    if (shape && (!shape->nested || alias.body.empty())) {
      unsigned budget = 4096;
      if (auto form = project_type(*shape, args, budget))
        return form;
    }
  }
  size_t index = 0;
  Map<Tokens> replacements;
  string pack;
  for (auto &p : alias.params) {
    auto &part = replacements[p.name];
    if (p.pack) {
      pack = p.name;
      for (; index < args.size(); ++index) {
        if (!part.empty())
          part.push_back({Kind::Punct, ",", alias.loc});
        part.insert(part.end(), args[index].begin(), args[index].end());
      }
    } else if (index < args.size()) {
      part = args[index++];
    } else if (!p.fallback.empty()) {
      for (auto &token : p.fallback) {
        auto found = replacements.find(token.text);
        if (found == replacements.end())
          part.push_back(token);
        else if (found->first != p.name)
          part.insert(part.end(), found->second.begin(), found->second.end());
        else
          return {};
      }
    } else
      return {};
  }
  if (index != args.size())
    return {};
  auto it = std::ranges::find(alias.body, "=", &Token::text);
  if (it == alias.body.end())
    return {};
  Tokens type;
  for (++it; it != alias.body.end() && !it->is(";"); ++it) {
    auto value = replacements.find(it->text);
    if (!it->id() || value == replacements.end()) {
      auto &token = type.emplace_back(*it);
      // Non-dependent names in the type-id belong to the alias's
      // defining scope, even for a specialization in another namespace.
      if (token.id() && !alias.scope.empty() && !(it - 1)->is("::") &&
          it + 1 != alias.body.end() && !(it + 1)->is("::")) {
        auto qualified = alias.scope + "::" + token.text;
        if (ctx.names.contains(qualified) ||
            ((it + 1)->is("<") && ctx.generic.contains(qualified)))
          token.text = "::" + qualified;
      }
      continue;
    }
    if (it->text == pack) {
      // More involved pack transformations require deduction against
      // the expansion pattern itself.
      if (it + 1 == alias.body.end() || !(it + 1)->is("..."))
        return {};
      ++it;
      if (value->second.empty() && !type.empty() && type.back().is(","))
        type.pop_back();
    }
    if (type.size() + value->second.size() > 2000000)
      fail(it->loc, "alias expansion token limit exceeded", "E.template");
    type.insert(type.end(), value->second.begin(), value->second.end());
  }
  return type;
}
} // namespace

std::optional<Tokens>
TemplateMatch::project(const DependentType &type, const Template &def,
                       const DependentClass::Field *field) {
  vector<Tokens> args;
  for (auto &param : def.params)
    args.push_back(Tokens{{Kind::Id, param.name, def.loc}});
  unsigned budget = 4096;
  return project_type(type, args, budget, field);
}

// Use the lexical context of the template-id for both pattern deduction
// and the alias nodes retained for substitution.
const Template *TemplateMatch::primary(Parser &scope,
                                       std::span<const Token> head) {
  string name;
  for (const auto &token : head) {
    if (token.is("::") && !name.empty())
      if (auto path = scope.namespace_target(name, token.loc))
        name = "::" + *path;
    name += token.text;
  }
  auto context = scope.semantic_context();
  for (auto &path : scope.ordinary_paths(name, &head.back().loc, true)) {
    auto found = scope.ctx.generic.find(path);
    if (found == scope.ctx.generic.end())
      continue;
    for (auto candidate : found->second) {
      if (context.excluded(path, candidate, context.definition))
        continue;
      if ((candidate->record && !candidate->partial) || candidate->alias)
        return candidate;
    }
    break;
  }
  return nullptr;
}

std::shared_ptr<const DependentApplication> TemplateMatch::nested_application(
    Context &ctx, const Template &def, std::span<const Token> &tokens,
    unsigned depth, PackExpansion *expansion, const ValueScope *names) {
  size_t end = tokens.front().is("::") ? 1 : 0;
  while (end < tokens.size() && tokens[end].id()) {
    if (std::ranges::find(def.params, tokens[end].text, &TemplateParam::name) !=
        def.params.end())
      return {};
    ++end;
    if (end == tokens.size() || !tokens[end].is("::"))
      break;
    ++end;
  }
  if (!end || end == tokens.size() || !tokens[end].is("<") ||
      !tokens[end - 1].id() || depth >= 96)
    return {};
  Parser p(ctx, Tokens(tokens.begin() + end, tokens.end()));
  p.ns = def.scope;
  p.owner = def.owner;
  p.scopes = def.environment;
  // A different specialization of the enclosing primary keeps its
  // written argument mapping, even when it later forms the same type.
  auto alias =
      names && names->class_head && names->class_name_length(def, tokens) == end
          ? names->class_head
          : primary(p, tokens.first(end));
  if (!alias || (!alias->record && !alias->alias_type))
    return {};
  auto args = p.template_args();
  auto use = DependentApplication::bind(ctx, def, *alias, tokens[end - 1].loc,
                                        args, depth + 1, expansion, names);
  if (!use)
    return {};
  use->template_site = tokens[end].template_site;
  tokens = tokens.last(p.tokens.size() - p.pos);
  return std::make_shared<DependentApplication>(std::move(*use));
}

const Template *TemplateMatch::expand_alias(Tokens &form,
                                            PendingArgument *written) const {
  const Template *context = &def;
  for (unsigned depth = 0; depth < 96; ++depth) {
    size_t start = 0;
    while (start < form.size() &&
           (form[start].is("const") || form[start].is("volatile") ||
            form[start].is("typename")))
      ++start;
    size_t end = start;
    if (end < form.size() && form[end].is("::"))
      ++end;
    while (end < form.size() && form[end].id()) {
      if (parameter_at(form, end))
        return nullptr;
      ++end;
      if (end == form.size() || !form[end].is("::"))
        break;
      ++end;
    }
    if (end == form.size() || !form[end].is("<") || end == start)
      return nullptr;
    Parser p(parser.ctx, Tokens(form.begin() + end, form.end()));
    p.ns = context->scope;
    p.owner = context->owner;
    p.scopes = context->environment;
    // [temp.arg.explicit] A supplied template-template argument binds
    // the primary (or alias) before deduction from its argument list.
    // Filter candidate base specializations using that binding too.
    const Template *alias = nullptr;
    if (context == &def && explicit_count && end == start + 1) {
      const auto &binding = parser.scopes.back();
      const auto &id = form[start];
      if (binding.template_heads.contains(id.text)) {
        auto type = bound_type(parser.ctx, binding, id.text, id.loc, true);
        if (type && type->k == K::Deduced)
          alias = type->deduction;
      }
    }
    if (!alias)
      alias = primary(p, std::span(form).subspan(start, end - start));
    if (!alias || alias->record)
      return alias;
    auto args = p.template_args();
    if (p.is("::"))
      return nullptr;
    auto type = substitute_alias(parser.ctx, *alias, args);
    if (!type || type->empty())
      return nullptr;
    compose(*type, std::span(form).first(start),
            std::span(p.tokens).subspan(p.pos));
    if (written && !depth) {
      if (start == 0 && p.done())
        written->alias = DependentApplication::bind(parser.ctx, def, *alias,
                                                    form[end - 1].loc, args);
      written->pattern = std::move(form);
    }
    form = std::move(*type);
    context = alias;
  }
  fail(form.front().loc, "alias expansion depth exceeded", "E.template");
}
} // namespace cf::front
