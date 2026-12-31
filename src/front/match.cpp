#include "front/match.hpp"
#include "front/diagnostic.hpp"
#include "front/function_pattern.hpp"
#include "front/reference.hpp"
#include "front/type_intrinsic.hpp"
#include <algorithm>

namespace cf::front {
namespace {
Tokens value_type_tokens(Ty type, const Loc &loc) {
  Tokens out;
  if (!type)
    return out;
  if (type->ptr()) {
    out = value_type_tokens(type->elem, loc);
    out.push_back({Kind::Punct, "*", loc});
    if (type->is_const)
      out.push_back({Kind::Id, "const", loc});
    if (type->is_volatile)
      out.push_back({Kind::Id, "volatile", loc});
    if (type->is_unaligned)
      out.push_back({Kind::Id, "__unaligned", loc});
    return out;
  }
  if (type->ref()) {
    out = value_type_tokens(type->elem, loc);
    out.push_back({Kind::Punct, type->k == K::RRef ? "&&" : "&", loc});
    return out;
  }
  if (type->is_const)
    out.push_back({Kind::Id, "const", loc});
  if (type->is_volatile)
    out.push_back({Kind::Id, "volatile", loc});
  if (type->is_unaligned)
    out.push_back({Kind::Id, "__unaligned", loc});
  auto name = string_view(type->plain->name);
  size_t pos = 0;
  while (pos < name.size()) {
    while (pos < name.size() && name[pos] == ' ')
      ++pos;
    if (pos >= name.size())
      break;
    if (name.substr(pos, 2) == "::") {
      out.push_back({Kind::Punct, "::", loc});
      pos += 2;
      continue;
    }
    size_t start = pos;
    while (pos < name.size() && name[pos] != ' ' && name.substr(pos, 2) != "::")
      ++pos;
    out.push_back({Kind::Id, string(name.substr(start, pos - start)), loc});
  }
  return out;
}

string canonical_builtin_int(const Tokens &tokens) {
  bool is_signed = false, is_unsigned = false, is_short = false, is_int = false,
       is_char = false;
  int longs = 0;
  for (const auto &t : tokens) {
    if (t.is("signed"))
      is_signed = true;
    else if (t.is("unsigned"))
      is_unsigned = true;
    else if (t.is("short"))
      is_short = true;
    else if (t.is("long"))
      ++longs;
    else if (t.is("int"))
      is_int = true;
    else if (t.is("char"))
      is_char = true;
    else
      return {};
  }
  if (is_char && !is_short && !longs && !is_int) {
    if (is_signed)
      return "signed char";
    if (is_unsigned)
      return "unsigned char";
    return "char";
  }
  if (is_char)
    return {};
  if (is_short && !longs)
    return is_unsigned ? "unsigned short" : "short";
  if (longs == 1 && !is_short)
    return is_unsigned ? "unsigned long" : "long";
  if (longs == 2 && !is_short)
    return is_unsigned ? "unsigned long long" : "long long";
  if (!is_short && !longs && (is_int || is_signed || is_unsigned))
    return is_unsigned ? "unsigned int" : "int";
  return {};
}

} // namespace

// Shared by matching [temp.arg.template] and equivalence [temp.over.link].
// A placeholder has no concrete type to compare in relaxed matching.
std::optional<string> canonical_value_type(const TemplateParam &p,
                                           const Parser *parser,
                                           const Template *owner_def,
                                           const Map<string> &renames,
                                           const Map<Tokens> *bindings) {
  if (!p.value_type && std::ranges::any_of(p.declared, [](const Token &t) {
        return t.is("auto");
      }))
    return std::nullopt;
  Tokens toks;
  if (p.value_type)
    toks = value_type_tokens(p.value_type, {});
  else if (parser && owner_def && !p.declared.empty()) {
    Template scope_def = *owner_def;
    for (const auto &[name, _] : renames) {
      if (std::ranges::find(scope_def.params, name, &TemplateParam::name) ==
          scope_def.params.end()) {
        TemplateParam dummy;
        dummy.name = name;
        dummy.type = true;
        scope_def.params.push_back(std::move(dummy));
      }
    }
    NormalizedArguments mapped;
    if (bindings)
      mapped.tokens = *bindings;
    toks = parser->normalize_template_type(scope_def, p.declared, 0,
                                           bindings ? &mapped : nullptr);
  } else
    toks = p.declared;
  if (toks.empty())
    return std::nullopt;
  adjust_array_parameter(toks);
  // Strip top-level cv-qualifiers per [temp.param]/6.
  int angle = 0, paren = 0;
  bool has_top_ref = false;
  size_t last_top_star = toks.size();
  size_t first_top_indirection = toks.size();
  for (size_t i = 0; i < toks.size(); ++i) {
    auto &t = toks[i];
    if (t.is("<"))
      ++angle;
    else if (t.is(">") && angle > 0)
      --angle;
    else if (t.is(">>") && angle > 0)
      angle = std::max(0, angle - 2);
    else if (t.is("("))
      ++paren;
    else if (t.is(")") && paren > 0)
      --paren;
    else if (!angle && !paren) {
      if (t.is("&") || t.is("&&")) {
        has_top_ref = true;
        if (first_top_indirection == toks.size())
          first_top_indirection = i;
      } else if (t.is("*")) {
        last_top_star = i;
        if (first_top_indirection == toks.size())
          first_top_indirection = i;
      }
    }
  }
  if (!has_top_ref && last_top_star < toks.size()) {
    // Remove only qualifiers of the outer pointer. A cv-qualifier in
    // a template argument or a function parameter belongs to that type.
    while (toks.back().is("const") || toks.back().is("volatile") ||
           toks.back().is("__unaligned"))
      toks.pop_back();
  }
  // The leaf is the outer type only if there is no top-level indirection.
  // Extract its qualifiers while visiting it, before dropping any tokens.
  size_t leaf_end = first_top_indirection;
  bool leaf_c = false, leaf_v = false, leaf_u = false;
  Tokens leaf_core;
  angle = paren = 0;
  for (size_t i = 0; i < leaf_end; ++i) {
    auto &t = toks[i];
    if (t.is("<"))
      ++angle;
    else if (t.is(">") && angle > 0)
      --angle;
    else if (t.is(">>") && angle > 0)
      angle = std::max(0, angle - 2);
    else if (t.is("("))
      ++paren;
    else if (t.is(")") && paren > 0)
      --paren;
    if (!angle && !paren && t.is("const"))
      leaf_c = true;
    else if (!angle && !paren && t.is("volatile"))
      leaf_v = true;
    else if (!angle && !paren && t.is("__unaligned"))
      leaf_u = true;
    else
      leaf_core.push_back(t);
  }
  if (leaf_end == toks.size())
    leaf_c = leaf_v = leaf_u = false;
  string builtin = canonical_builtin_int(leaf_core);
  Tokens normalized;
  if (leaf_c)
    normalized.push_back({Kind::Id, "const", {}});
  if (leaf_v)
    normalized.push_back({Kind::Id, "volatile", {}});
  if (leaf_u)
    normalized.push_back({Kind::Id, "__unaligned", {}});
  if (!builtin.empty()) {
    size_t pos = 0;
    while (pos < builtin.size()) {
      size_t space = builtin.find(' ', pos);
      normalized.push_back({Kind::Id, builtin.substr(pos, space - pos), {}});
      if (space == string::npos)
        break;
      pos = space + 1;
    }
  } else
    normalized.insert(normalized.end(), leaf_core.begin(), leaf_core.end());
  normalized.insert(normalized.end(), toks.begin() + leaf_end, toks.end());
  string out;
  bool qualified = false;
  for (const auto &t : normalized) {
    if (!out.empty())
      out += ' ';
    auto it = (!qualified && t.id()) ? renames.find(t.text) : renames.end();
    out += it != renames.end() ? it->second : t.text;
    qualified = t.is("::") || t.is(".") || t.is("->") ||
                (qualified && t.is("template"));
  }
  return out;
}

namespace {
template <class Compare>
bool accepts_parameters(const vector<TemplateParam> &expected,
                        const vector<TemplateParam> &provided,
                        const Compare &match_value, bool rewrite,
                        Map<string> expected_names = {},
                        Map<string> provided_names = {}) {
  size_t index = 0;
  size_t pos = expected_names.size();
  // [temp.arg.template] The one-to-many pack match requires equivalent
  // constant parameter types. A fixed list can instead be rewritten as
  // arguments of the supplied class or alias template.
  rewrite = rewrite && std::ranges::none_of(expected, &TemplateParam::pack);
  for (auto &param : expected) {
    do {
      if (index == provided.size())
        return param.pack;
      auto &arg = provided[index];
      if (arg.type != param.type || arg.template_kind != param.template_kind ||
          bool(arg.template_params) != bool(param.template_params))
        return false;
      if (arg.template_params &&
          !accepts_parameters(
              *param.template_params, *arg.template_params, match_value,
              rewrite && param.template_kind == TemplateKind::Type,
              expected_names, provided_names))
        return false;
      if (!arg.type &&
          !match_value(param, arg, expected_names, provided_names, rewrite))
        return false;
      string slot = "$P" + to_string(pos++);
      if (!param.name.empty())
        expected_names[param.name] = slot;
      if (!arg.name.empty())
        provided_names[arg.name] = slot;
      if (arg.pack)
        break;
      ++index;
    } while (param.pack);
  }
  return std::all_of(
      provided.begin() + index, provided.end(),
      [](const auto &param) { return param.pack || param.has_default(); });
}

// The parameter names in the rewrite denote dependent values. A
// conversion between integral types need not be non-narrowing for every
// possible value. bind_value checks the converted constant expression at
// each actual use. Neither redeclaration equivalence nor template argument
// identity is changed by this relation.
bool constant_parameter_conversion(Ty from, Ty to) {
  if (!from || !to)
    return false;
  if (to->integral() &&
      (from->integral() || (from->k == K::Enum && !from->scoped)))
    return true;
  return qualification_value(from, to);
}
} // namespace

bool TemplateParam::compatible(Ty argument) const {
  if (!argument)
    return false;
  if (!template_params)
    return argument->k != K::Deduced;
  return argument->k == K::Deduced && argument->deduction &&
         template_kind == argument->deduction->kind();
}

bool TemplateMatch::accepts(const TemplateParam &param, Ty argument,
                            const Scope &binding) const {
  if (!param.compatible(argument))
    return false;
  if (!param.template_params)
    return true;
  // [temp.arg.template] The argument may have been deduced before the
  // types in this head. Only the earlier declarations in the outer head
  // are now bound. Inner parameters still correspond by position.
  const auto &supplied = *argument->deduction;
  auto match_value = [&](const TemplateParam &slot, const TemplateParam &actual,
                         const Map<string> &left, const Map<string> &right,
                         bool rewrite) {
    auto provided = canonical_value_type(actual, &parser, &supplied, right);
    // A nested-name-specifier can depend on a parameter. The member
    // following it is never a reference to a same-spelled parameter.
    auto dependencies = [&](const TemplateParam &p, const Map<string> &names) {
      bool inner = false, bound = false, qualified = false;
      if (!p.value_type)
        for (auto &t : p.declared) {
          if (!qualified && t.id()) {
            if (names.contains(t.text))
              inner = true;
            else if (binding.names.contains(t.text) ||
                     binding.vars.contains(t.text) ||
                     binding.packs.contains(t.text))
              bound = true;
          }
          qualified = t.is("::") || t.is(".") || t.is("->") ||
                      (qualified && t.is("template"));
        }
      return std::pair{inner, bound};
    };
    if (!slot.value_type &&
        std::ranges::any_of(slot.declared,
                            [](const Token &t) { return t.is("auto"); }))
      return rewrite || slot.pack || !provided;
    auto [inner, bound] = dependencies(slot, left);
    bool supplied_inner = dependencies(actual, right).first;
    // [temp.arg.template] The rewrite can leave a constant pack's
    // element type dependent on the preceding parameters of either
    // inner head. Compare kinds here. parameter_arguments binds the
    // requested head at the use site, then bind checks the actual
    // converted arguments, including narrowing, on the supplied head.
    if (slot.pack && (inner || supplied_inner))
      return true;
    if (!bound || inner) {
      if (!provided)
        return true;
      Map<Tokens> mapped;
      if (bound)
        for (auto &[name, type] : binding.names)
          if (!left.contains(name) && type && type->k != K::Deduced)
            mapped[name] = value_type_tokens(type, {});
      if (canonical_value_type(slot, &parser, &def, left,
                               mapped.empty() ? nullptr : &mapped) == provided)
        return true;
    }

    // [temp.param] Form each non-dependent type in its own lexical
    // environment. The adjustments for arrays and functions also apply
    // when the type comes through an alias.
    auto adjusted = [&](const TemplateMatch &match, const TemplateParam &p,
                        const Scope &scope) -> Ty {
      if (p.value_type)
        return p.value_type->k == K::Fn || p.value_type->array()
                   ? parser.ty.decay(p.value_type)
                   : p.value_type->plain;
      Parser type(parser.ctx, p.value_pattern ? Tokens{} : p.declared);
      auto t = match.declared_type(type, p, scope);
      if (!type.done())
        return nullptr;
      if (t->k == K::Fn || t->array())
        t = type.ty.decay(t);
      if (t->object())
        type.complete_class(t, match.def.loc);
      return structural(t) ? t->plain : nullptr;
    };
    // A bare earlier type parameter can become an integral type at
    // application. A pointer or reference pattern has its own form.
    auto variable_type = [](const TemplateParam &p, const Map<string> &names) {
      return p.declared.size() == 1 && names.contains(p.declared[0].text);
    };
    try {
      auto from = inner ? nullptr : adjusted(*this, slot, binding);
      if (!inner && !from)
        return false;
      if (!provided)
        return true;
      if (supplied_inner)
        return rewrite && from && from->integral() &&
               variable_type(actual, right);
      auto to = adjusted(TemplateMatch{parser, supplied}, actual, {});
      if (!to)
        return false;
      if (inner)
        return rewrite && to->integral() && variable_type(slot, left);
      return from == to || (rewrite && constant_parameter_conversion(from, to));
    } catch (const Error &) {
      return false;
    }
  };
  if (!accepts_parameters(*param.template_params, supplied.params, match_value,
                          param.template_kind == TemplateKind::Type))
    return false;
  // [temp.arg.template] Ignore constraints on the argument if the
  // corresponding template template parameter is unconstrained.
  if ((param.template_constraint.empty() && !param.template_constraint_expr) ||
      supplied.constraint.empty())
    return true;
  auto head = param.parameter_head(def.loc);
  head.scope = param.template_scope.empty() ? def.scope : param.template_scope;
  head.owner = def.owner;
  head.environment = def.environment;
  if (head.constraint.empty()) {
    const auto &context =
        head.constraint_context ? *head.constraint_context : head;
    Parser::add_constraint(head,
                           head.constraint_expr->canonical_tokens(context));
  }
  return parser.more_constrained(head, supplied, false);
}

bool TemplateMatch::resolved_arguments(const Template &def, size_t arity) {
  if (def.owner || def.partial ||
      (!def.constraint.empty() && !def.constraint_expr) ||
      !def.trailing.empty())
    return false;
  for (size_t i = 0; i < def.params.size(); ++i) {
    const auto &p = def.params[i];
    if (p.template_params) {
      if (p.template_kind == TemplateKind::Variable ||
          (p.pack &&
           (!def.is_concept || p.template_kind != TemplateKind::Concept)))
        return false;
    } else if (!p.type && !DependentValue::supported(p))
      return false;
  }
  auto count = def.params.size();
  if (count && def.params.back().pack)
    --count;
  else if (arity > count)
    return false;
  for (size_t i = arity; i < count; ++i)
    if (!def.params[i].default_type && !def.params[i].default_value)
      return false;
  return true;
}

// Keep the original type and value bindings for an alias even if its
// target discards arguments. Defaults and constraints use the template's
// own context, just as they would in a written template-id.
Result<string>
TemplateMatch::bind_resolved(Parser &binding, const Template &def,
                             const vector<TemplateArgument> &arguments,
                             const Loc &loc,
                             vector<TemplateDefault> *defaults) {
  binding.ns = def.scope;
  binding.push();
  string key;
  try {
    Parser::FunctionDeduction state{false};
    state.defaults = defaults;
    key = binding.bind(def, TemplateArguments(arguments), {}, loc, binding,
                       nullptr, defaults ? &state : nullptr);
  } catch (const Error &error) {
    // A probe can fail while forming an omitted type. Preserve the
    // operator location and propagate errors in required definitions.
    if (invalid_signature(error) ||
        (error.notes.empty() && error.code == "E.constexpr"))
      return std::unexpected(error);
    throw;
  }
  if (key.empty())
    return failure("invalid specialization of '" + def.name + "'", "E.template",
                   loc);
  return key;
}

// [temp.param] A use of a template template parameter sees the
// defaults on that parameter. Resolve them before binding the actual
// template, which can have different defaults of its own.
Result<vector<TemplateArgument>>
TemplateMatch::resolve_head(Context &ctx, const TemplateParam &head,
                            const vector<TemplateArgument> &arguments,
                            const Loc &loc, const Scope *outer) {
  auto signature = head.parameter_head(loc);
  // Semantic substitution must not reparse source tokens for a head
  // that already has a bound constraint expression.
  if (signature.constraint_expr)
    signature.semantic_constraint = true;
  if (outer && (signature.constraint_context ||
                std::ranges::any_of(signature.params, [](auto &p) {
                  return bool(p.default_context) || bool(p.value_context);
                })))
    signature.environment.push_back(*outer);
  Parser use(ctx, {});
  auto key = bind_resolved(use, signature, arguments, loc);
  if (!key)
    return std::unexpected(key.error());
  return template_instance(signature, use.scopes.back()).args;
}

// [temp.inst] A class specialization can remain incomplete. An alias
// needs its denoted type now, including the enclosing bindings of a
// member alias supplied as a template template argument.
Result<Ty> TemplateMatch::apply_type(Context &ctx, const Template &def,
                                     const vector<TemplateArgument> &arguments,
                                     const Loc &loc, const TemplateParam *head,
                                     const Scope *outer,
                                     vector<TemplateDefault> *defaults) {
  if (head) {
    auto values = resolve_head(ctx, *head, arguments, loc, outer);
    if (!values)
      return std::unexpected(values.error());
    return apply_type(ctx, def, *values, loc);
  }
  Parser binding(ctx, def.record || def.alias_type ? Tokens{} : def.body);
  binding.template_depth = 1;
  auto key = bind_resolved(binding, def, arguments, loc, defaults);
  if (!key)
    return std::unexpected(key.error());
  if (def.record)
    return binding.name_class(def, *key, loc);
  try {
    return binding.instantiate_class(def, *key, loc);
  } catch (const Error &error) {
    if (invalid_signature(error))
      return std::unexpected(error);
    throw;
  }
}

Expr TemplateMatch::convert_value(Context &ctx, Ty type, Expr value) {
  return Parser(ctx, {}).constant_argument(type, value);
}

void Scope::bind_type(const TemplateParam &param, const string &id, Ty type) {
  names[id] = type;
  local_arguments |= type->unit_local;
  if (param.template_params)
    template_heads[id] = std::make_shared<TemplateParam>(param);
}

TemplateInstance template_instance(const Template &def, const Scope &binding) {
  TemplateInstance instance{def.name};
  auto add = [&](const string &name, bool type) {
    if (type) {
      if (binding.names.contains(name))
        instance.args.push_back({binding.names.at(name)});
    } else if (binding.vars.contains(name)) {
      auto var = binding.vars.at(name);
      instance.args.push_back({var->type, var->folded});
    }
  };
  for (auto &param : def.params) {
    if (param.pack) {
      if (binding.packs.contains(param.name))
        for (auto &name : binding.packs.at(param.name).names)
          add(name, param.type);
    } else
      add(param.name, param.type);
  }
  return instance;
}

const TemplateParam *TemplateMatch::parameter(const Token &token) const {
  if (!token.id())
    return nullptr;
  for (size_t i = 0; i < def.params.size(); ++i) {
    auto &p = def.params[i];
    if ((i >= explicit_count || p.pack) && p.name == token.text)
      return &p;
  }
  return nullptr;
}
// A qualified member can have the same spelling as a template parameter.
// Only a name found by unqualified lookup can denote the parameter here.
const TemplateParam *TemplateMatch::parameter_at(std::span<const Token> form,
                                                 size_t pos) const {
  auto *param = parameter(form[pos]);
  if (!param || !pos)
    return param;
  if (form[pos - 1].is("template"))
    --pos;
  if (!pos)
    return param;
  if (form[pos - 1].is("::") || form[pos - 1].is("."))
    return nullptr;
  if (form[pos - 1].is("->")) {
    // A trailing return type in a function declarator starts with the
    // same token as member access. Find its placeholder outside the
    // parameter list, without looking out of an unevaluated operand.
    size_t depth = 0;
    for (size_t i = pos - 1; i--;) {
      if (form[i].is(")"))
        ++depth;
      if (form[i].is("(")) {
        if (!depth)
          break;
        --depth;
      }
      if (!depth && form[i].is("auto"))
        return param;
    }
    return nullptr;
  }
  return param;
}
bool TemplateMatch::any(std::span<const Token> form) const {
  for (size_t i = 0; i < form.size(); ++i)
    if (parameter_at(form, i))
      return true;
  return false;
}
const TemplateInstance *TemplateMatch::instance(Ty type) const {
  auto it = parser.ctx.instances.find(type->plain);
  return it == parser.ctx.instances.end() ? nullptr : &it->second;
}
bool TemplateMatch::expansion(const Tokens &form, size_t size) {
  // [temp.variadic] Only the packs expanded by the same ellipsis must
  // agree in length. Another parameter can deduce an independent pack.
  for (size_t i = 0; i < form.size(); ++i)
    if (auto p = parameter_at(form, i); p && p->pack && !pack_query(form, i)) {
      auto &bound = packs[p->name];
      if (bound.size && *bound.size != size)
        return false;
      bound.size = size;
    }
  return true;
}
bool TemplateMatch::capture(const TemplateParam &param, TemplateArgument arg) {
  // Check the kind immediately. Dependent heads need all earlier
  // arguments, which may come from a later function parameter.
  if (param.type == bool(arg.value) ||
      (param.type && !param.compatible(arg.type)))
    return false;
  auto same_value = [&](Expr previous) {
    if (arg.type->ref())
      return equivalent_values(parser.ctx,
                               parser.address(previous, previous->loc),
                               parser.address(arg.value, arg.value->loc));
    if (param.declared.size() == 1 && param.declared.front().is("auto") &&
        previous->type->plain != arg.value->type->plain)
      return false;
    return equivalent_values(parser.ctx, previous, arg.value);
  };
  if (param.pack) {
    auto &elements = packs[param.name].elements;
    if (pack_position < elements.size()) {
      auto previous = elements[pack_position];
      return param.type ? previous.type == arg.type
                        : same_value(previous.value);
    }
    if (pack_position != elements.size())
      return false;
    elements.push_back(arg);
  } else if (param.type) {
    auto bound = std::ranges::find(bound_types, param.name);
    if (bound != bound_types.end()) {
      bound_types.erase(bound);
      types.erase(param.name);
    }
    auto [it, inserted] = types.emplace(param.name, arg.type);
    if (!inserted && it->second != arg.type)
      return false;
  } else {
    auto [it, inserted] = values.emplace(param.name, arg.value);
    if (!inserted && !same_value(it->second))
      return false;
  }
  return true;
}
// [temp.deduct.general] Before substituting the return type, a call
// must admit implicit conversions for originally non-dependent parameters.
// Leave compound declarators and dependent forms to overload resolution.
bool TemplateMatch::convertible(const Tokens &form, Expr argument) const {
  if (form.empty() || !argument->type)
    return true;
  for (auto &token : form) {
    if (token.is("="))
      break;
    if (token.template_parameter || token.is("auto") || token.is("decltype") ||
        token.is("typename") || token.is("...") || token.is("(") ||
        token.is("[") || token.is("<"))
      return true;
  }
  Parser p(parser.ctx, form);
  p.scopes = def.environment;
  p.ns = def.scope;
  p.owner = def.friend_class ? def.friend_class : def.owner;
  p.template_depth = parser.template_depth;
  Spec spec;
  auto base = p.specifiers(spec, SpecifierUse::Type, true);
  auto target = p.declarator(base, true).type;
  if (!p.done() && !p.is("="))
    return true;
  if (target->array() || target->k == K::Fn)
    target = p.ty.decay(target);
  return parser.rank(argument, target) < 99;
}

// Compare the converted values of constant template arguments. A plain
// auto parameter deduces its own type from the written expression, even
// when the actual argument has the same bits in a different type.
bool TemplateMatch::matches_constant(Parser &input, TemplateArgument actual,
                                     const TemplateParam *slot) {
  auto written = input.expression();
  if (!slot)
    return equivalent_values(input.ctx, written, actual.value);
  if (slot->declared.size() == 1 && slot->declared.front().is("auto")) {
    written = input.decay(written);
    if (!written->type || written->type->plain != actual.type->plain)
      return false;
  } else if (!written->type || written->type->plain != actual.type->plain)
    written = input.constant_argument(actual.type, written);
  if (actual.type->ref())
    return equivalent_values(input.ctx, input.address(written, written->loc),
                             input.address(actual.value, actual.value->loc));
  return equivalent_values(input.ctx, written, actual.value);
}
// Expand inner lists before selecting a position in an enclosing pack.
// A fixed argument can name a pack from the declaring class even when
// it contains no parameters of the member template being deduced.
bool TemplateMatch::select_pack_element(Parser &input, size_t position) {
  if (std::ranges::none_of(input.scopes,
                           [](const Scope &s) { return !s.packs.empty(); }))
    return true;
  input.expand_packs();
  for (size_t i = 0; i < input.tokens.size(); ++i) {
    auto &token = input.tokens[i];
    if (token.id() && !pack_query(input.tokens, i))
      if (auto names = input.pack(token.text)) {
        if (position >= names->size())
          return false;
        token.text = (*names)[position];
      }
  }
  return true;
}

bool TemplateMatch::fixed(Tokens form, TemplateArgument arg,
                          const TemplateParam *slot) {
  Parser p(parser.ctx, std::move(form));
  p.scopes = def.environment;
  // [temp.arg.explicit] The explicit prefix has already been bound
  // before call deduction. Compare it during each trial, so different
  // base specializations can be distinguished before ambiguity testing.
  if (explicit_count)
    p.scopes.push_back(parser.scopes.back());
  p.ns = def.scope;
  p.owner = def.friend_class ? def.friend_class : def.owner;
  p.template_depth = parser.template_depth;
  if (def.partial)
    ++order;
  try {
    if (!select_pack_element(p, pack_position))
      return false;
    if (arg.value)
      return matches_constant(p, arg, slot) && p.done();
    auto t = p.type_id(true);
    return p.done() && t == arg.type;
  } catch (const Error &error) {
    if (error.code == "E.static_assert" ||
        (!error.notes.empty() && error.code != "E.constexpr"))
      throw;
    return false;
  }
}
bool TemplateMatch::template_id(const vector<Tokens> &forms,
                                const TemplateInstance &instance, bool exact) {
  auto &args = instance.args;
  bool expanding =
      !forms.empty() && !forms.back().empty() && forms.back().back().is("...");
  // A template-id in a specialization, a deduction guide or a nested
  // parameter type denotes the same completed argument list. Omission
  // is possible only for a default, never for a nonempty trailing pack.
  const Template *primary = nullptr;
  bool omitted = !expanding && args.size() > forms.size();
  if (omitted || std::ranges::any_of(args, &TemplateArgument::value)) {
    auto found = parser.ctx.generic.find(instance.name);
    if (found != parser.ctx.generic.end())
      for (auto *candidate : found->second)
        if ((candidate->record || candidate->variable) && !candidate->partial) {
          primary = candidate;
          break;
        }
  }
  if (omitted && (!primary || !default_arguments(*primary, args, forms.size())))
    return false;
  return list(forms,
              std::span(args).first(omitted ? forms.size() : args.size()),
              exact, primary);
}
bool TemplateMatch::list(const vector<Tokens> &forms,
                         std::span<const TemplateArgument> args, bool exact,
                         const Template *primary) {
  bool expanding =
      !forms.empty() && !forms.back().empty() && forms.back().back().is("...");
  auto fixed = forms.size() - size_t(expanding);
  if (args.size() < fixed || (args.size() != fixed && !expanding))
    return false;
  auto use = exact ? Use::Exact : Use::Type;
  auto match = [&](const Tokens &form, size_t i) {
    const TemplateParam *slot = nullptr;
    if (args[i].value && primary && !primary->params.empty())
      slot = &primary->params[std::min(i, primary->params.size() - 1)];
    return argument(form, args[i], use, false, slot);
  };
  for (size_t i = 0; i < fixed; ++i)
    if (!match(forms[i], i))
      return false;
  if (expanding) {
    Tokens form = forms.back();
    form.pop_back();
    int before = order;
    if (!expansion(form, args.size() - fixed))
      return false;
    auto previous = pack_position;
    for (size_t i = fixed; i < args.size(); ++i) {
      pack_position = i - fixed;
      if (!match(form, i))
        return false;
    }
    pack_position = previous;
    order = before;
  }
  return true;
}
// An omitted argument of a template-id denotes that template's
// default, not a wildcard. Check it in the primary's lexical environment
// with the preceding actual arguments in scope ([temp.param]).
bool TemplateMatch::default_arguments(const Template &primary,
                                      const vector<TemplateArgument> &args,
                                      size_t count) {
  Scope bound;
  for (size_t i = 0; i < args.size(); ++i) {
    if (i >= primary.params.size() || primary.params[i].pack)
      return false;
    auto &param = primary.params[i];
    auto &arg = args[i];
    if (i >= count) {
      if (!param.has_default())
        return false;
      Parser value(parser.ctx, param.default_type || param.default_value
                                   ? Tokens{}
                                   : param.fallback);
      value.ns = primary.scope;
      value.owner = primary.friend_class ? primary.friend_class : primary.owner;
      value.scopes = primary.environment;
      value.scopes.push_back(bound);
      value.template_depth = parser.template_depth;
      try {
        const auto &context =
            param.default_context ? *param.default_context : primary;
        if (param.type) {
          auto type = param.default_type
                          ? require_input(param.default_type->substitute(
                                parser.ctx, context, bound, nullptr, &value))
                          : value.template_argument(param);
          if (type != arg.type)
            return false;
        } else {
          if (!arg.value)
            return false;
          // Complete the default exactly as an ordinary template argument.
          // In particular a semantic image has no expression to reparse,
          // and its stored value has not yet undergone parameter conversion.
          auto result = param.default_value
                            ? require_input(param.default_value->substitute(
                                  value.ctx, context, bound))
                            : value.expression();
          string key;
          auto &loc = param.default_site();
          TemplateMatch{value, primary}.bind_value(param, param.name, result,
                                                   loc, key);
          auto var = value.scopes.back().vars.at(param.name);
          if (var->type != arg.type)
            return false;
          auto identity = [&](Expr e) {
            return arg.type->ref() ? value.address(e, loc) : e;
          };
          if (!equivalent_values(value.ctx, identity(var->folded),
                                 identity(arg.value)))
            return false;
        }
        if (!value.done())
          return false;
      } catch (const Error &e) {
        if (e.code == "E.static_assert" || !e.notes.empty())
          throw;
        return false;
      }
      if (def.partial)
        ++order;
    }
    if (param.type)
      bound.bind_type(param, param.name, arg.type);
    else {
      auto var = parser.ctx.variable(param.name, arg.type, primary.loc,
                                     Storage::Enumerator);
      var->constant = true;
      var->folded = arg.value;
      bound.vars[param.name] = var;
    }
  }
  return true;
}
bool TemplateMatch::bind_partial(Scope &binding, const Loc &loc,
                                 std::optional<Error> *reason) const {
  auto put = [&](const string &name, Expr value) {
    auto var = parser.ctx.variable(name, value->type, loc, Storage::Enumerator);
    var->constant = true;
    var->folded = value;
    binding.vars[name] = var;
  };
  for (auto &p : def.params) {
    if (p.pack) {
      auto &bound_pack = binding.packs[p.name];
      bound_pack.type = p.type;
      auto &keys = bound_pack.names;
      if (!packs.contains(p.name))
        continue;
      auto &elements = packs.at(p.name).elements;
      for (size_t i = 0; i < elements.size(); ++i) {
        auto name = "__cf_pack_" + p.name + "_" + to_string(i);
        keys.push_back(name);
        if (p.type) {
          if (!accepts(p, elements[i].type, binding))
            return false;
          binding.bind_type(p, name, elements[i].type);
        } else
          put(name, elements[i].value);
      }
    } else if (p.type) {
      if (!types.contains(p.name) || !accepts(p, types.at(p.name), binding))
        return false;
      binding.bind_type(p, p.name, types.at(p.name));
    } else {
      if (!values.contains(p.name))
        return false;
      put(p.name, values.at(p.name));
    }
  }
  return check_arguments(binding, reason);
}
bool TemplateMatch::check_arguments(const Scope &binding,
                                    std::optional<Error> *reason) const {
  // [temp.deduct.type] Check non-deduced contexts only after all
  // parameters have been determined, including parameters appearing
  // later in the specialization argument list.
  for (auto &check : pending_arguments) {
    if (last_substitution) {
      *last_substitution =
          Json{{"method", check.alias ? "dependent-type" : "token-replay"},
               {"location", check.pattern.front().loc.json()},
               {"expected_type", check.actual.type->name}};
    }
    if (check.alias) {
      auto &alias = *check.alias;
      auto formed =
          alias.substitute(parser.ctx, def, binding, last_substitution);
      if (last_substitution) {
        (*last_substitution)["alias"] = alias.pattern->name;
        (*last_substitution)["location"] = alias.loc.json();
        (*last_substitution)["arguments"] = int(alias.arguments.size());
        if (formed)
          (*last_substitution)["type"] = (*formed)->name;
      }
      if (!formed) {
        if (reason)
          *reason = std::move(formed).error();
        return false;
      }
      if (*formed != check.actual.type)
        return false;
      continue;
    }
    Parser value(parser.ctx, check.pattern);
    value.scopes = def.environment;
    value.scopes.push_back(binding);
    value.ns = def.scope;
    value.owner = def.friend_class ? def.friend_class : def.owner;
    value.template_depth = parser.template_depth;
    try {
      if (!select_pack_element(value, check.index))
        return false;
      if (check.actual.value) {
        if (!matches_constant(value, check.actual, check.slot))
          return false;
      } else if (value.type_id(true) != check.actual.type)
        return false;
      if (!value.done())
        return false;
    } catch (const Error &error) {
      if (error.code == "E.static_assert" ||
          (!error.notes.empty() && error.code != "E.constexpr"))
        throw;
      if (reason)
        *reason = error;
      return false;
    }
  }
  return true;
}

bool TemplateMatch::argument(Tokens form, TemplateArgument arg, Use use,
                             bool lvalue, const TemplateParam *slot) {
  bool call = use == Use::Call || use == Use::Conversion ||
              use == Use::ReferenceConversion;
  bool exact = use == Use::Exact;
  if (form.empty() || !arg.type)
    return false;
  auto &ty = parser.ty;
  auto defer = [&] {
    // Function parameters in a non-deduced context are substituted after
    // deduction. Leave their conversions to the resulting overload set.
    if (def.partial)
      pending_arguments.push_back(
          {std::move(form), arg, pack_position, {}, slot});
    return true;
  };
  auto check_fixed = [&] {
    if (!def.partial && !exact)
      return true;
    return fixed(std::move(form), arg, slot);
  };
  if (!any(form))
    return check_fixed();
  if (arg.value) {
    if (form.size() != 1)
      return defer();
    auto p = parameter(form[0]);
    if (!p || p->type)
      return false;
    // [temp.deduct.type] The deduced value supplies deductions for its
    // own declared type, e.g. T and V in template<class T, T V>.
    if (use == Use::ArrayBound) {
      if (p->value_type && !p->value_type->integral())
        return false;
      if (p->declared.size() == 1)
        if (auto type = parameter(p->declared.front());
            type && type->type && !type->pack &&
            types.emplace(type->name, arg.type).second)
          bound_types.push_back(type->name);
    } else if (p->value_type && slot) {
      auto t = p->value_type;
      if (t->array() || t->k == K::Fn)
        t = ty.decay(t);
      if (t->k != K::Auto && t->plain != arg.type->plain)
        return false;
    } else if (!p->value_type && any(p->declared) &&
               !argument(p->declared, {arg.type->plain}, Use::Exact))
      return false;
    return capture(*p, arg);
  }

  // [temp.alias] Deduce against the expanded type, then substitute into
  // the written alias as well. Even an unused argument of void_t must
  // form a valid type in the immediate context of a specialization.
  PendingArgument written{{}, arg, pack_position};
  auto declared = expand_alias(form, def.partial ? &written : nullptr);
  if (call)
    adjust_array_parameter(form, use == Use::Conversion);
  if (!written.pattern.empty())
    pending_arguments.push_back(std::move(written));
  if (!any(form))
    return check_fixed();
  if (auto matched = function_pattern(form, arg.type, use))
    return *matched;

  // A non-parenthesized M C::* can also bind M to a function type.
  if (auto pointer = MemberPointerPattern::parse(form)) {
    if (use == Use::Call && !has_deducible_parameter(form))
      return true;
    auto actual = arg.type;
    if (use == Use::Call && pointer->reference == K::Void)
      actual = ty.decay(actual);
    if (!call && pointer->reference != K::Void) {
      if (actual->k != pointer->reference)
        return false;
      actual = actual->elem;
    }
    for (size_t i = pointer->cv.size(); i--;) {
      if (actual->k != (i ? K::Ptr : K::Member))
        return false;
      unsigned cv = unsigned(actual->is_const) |
                    (unsigned(actual->is_volatile) << 1) |
                    (unsigned(actual->is_unaligned) << 2);
      if (!call && use != Use::Qualified && cv != pointer->cv[i])
        return false;
      if (i)
        actual = actual->elem;
    }
    ++order;
    auto part = exact ? Use::Exact : Use::Type;
    auto member_use = call || use == Use::Qualified ? Use::Qualified : part;
    return argument(std::move(pointer->owner), {actual->record->type}, part) &&
           argument(std::move(pointer->member), {actual->elem}, member_use);
  }

  // Parse only the declarator layers that participate in deduction. The
  // resulting full declaration is parsed after substitution, using normal
  // lookup, conversions, and overload viability checks.
  Tokens outer;
  vector<Tokens> nested;
  string name;
  const TemplateParam *head = nullptr;
  size_t left = form.size();
  bool deferred_element = false;
  auto array = array_declarator(form);
  for (size_t i = array; i < form.size(); ++i) {
    if (form[i].is("="))
      break;
    if (form[i].is("...") && i + 1 < form.size() && form[i + 1].is("[") && i &&
        form[i - 1].id()) {
      deferred_element = true;
      Parser operand(parser.ctx, Tokens(form.begin() + i + 1, form.end()));
      operand.group("[", "]");
      i += operand.pos;
      continue;
    }
    if (form[i].is("decltype") || type_transform(form[i])) {
      deferred_element = true;
      Parser operand(parser.ctx, Tokens(form.begin() + i + 1, form.end()));
      operand.group("(", ")");
      i += operand.pos;
      continue;
    }
    if (form[i].is("::") && i && parameter_at(form, i - 1))
      deferred_element = true;
    if (form[i].is("<") && i && form[i - 1].id()) {
      name = form[i - 1].text;
      head = parameter_at(form, i - 1);
      Parser arguments(parser.ctx, Tokens(form.begin() + i, form.end()));
      nested = arguments.template_args();
      if (arguments.is("::"))
        deferred_element = true;
      size_t rest = arguments.tokens.size() - arguments.pos;
      i = form.size() - rest - 1;
    } else if (form[i].is("[")) {
      left = i;
      break;
    } else
      outer.push_back(form[i]);
  }
  // [temp.deduct.call] When every parameter of a template-id occurs
  // in a non-deduced context, its outer shape need not match either.
  // Substitute after the other arguments have supplied the bindings,
  // then let overload resolution check the actual conversion.
  if (use == Use::Call && !name.empty() && !has_deducible_parameter(form))
    return true;
  // [temp.deduct.type] A non-deduced element type such as
  // typename Id<T>::type still permits deduction of an array bound.
  if (deferred_element && left == form.size())
    return defer();
  Ty actual = arg.type;
  auto has = [&](string_view s) {
    return std::ranges::any_of(outer, [&](auto &t) { return t.is(s); });
  };
  bool rv = has("&&"), ref = rv || has("&");
  if (call && !ref)
    actual = ty.decay(actual);
  if (!call && ref) {
    if (!actual->ref() || rv != (actual->k == K::RRef))
      return false;
    actual = actual->elem;
    ++order;
  }

  bool array_pattern = left < form.size();
  // Peel a parenthesized pointer outside the array dimensions. The
  // remaining pointer operators belong to the element type.
  if (array_pattern && !ref && !outer.empty() && outer.back().is(")")) {
    auto open = std::ranges::find(outer, "(", &Token::text);
    if (open != outer.end() && (open + 1)->is("*")) {
      for (auto it = open + 1; it->is("*"); ++it) {
        if (!actual->ptr())
          return false;
        actual = actual->elem;
        ++order;
      }
      outer.erase(open, outer.end());
    }
  }
  while (left < form.size() && form[left].is("[")) {
    if (!actual->array())
      return false;
    size_t right = left + 1;
    while (right < form.size() && !form[right].is("]"))
      ++right;
    if (right == form.size())
      return false;
    if (right != left + 1) {
      // An array of unknown bound supplies no value to deduce or compare.
      if (!actual->count)
        return false;
      auto width =
          parser.ctx.literal(form[left].loc, ty.size_type(), actual->count);
      if (!argument(Tokens(form.begin() + left + 1, form.begin() + right),
                    {ty.size_type(), width}, Use::ArrayBound))
        return false;
    } else if (def.partial && actual->count)
      return false;
    left = right + 1;
    actual = actual->elem;
    ++order;
  }

  if (array)
    return argument(Tokens(form.begin(), form.begin() + array), {actual},
                    call ? Use::Qualified : use);
  if (deferred_element)
    return defer();

  bool cv = false;
  int stars = 0;
  // cv-qualifiers bind to the immediately preceding pointer layer or
  // to the base type. Work from the outermost layer toward the base.
  auto remove_cv = [&](bool c, bool v, bool u) {
    if (!c && !v && !u)
      return true;
    if (!call && use != Use::Qualified &&
        ((c && !actual->is_const) || (v && !actual->is_volatile) ||
         (u && !actual->is_unaligned)))
      return false;
    order += int(actual->is_const && c) + int(actual->is_volatile && v) +
             int(actual->is_unaligned && u);
    actual = ty.qualify(actual->plain, actual->is_const && !c,
                        actual->is_volatile && !v, actual->is_unaligned && !u);
    cv = true;
    return true;
  };
  bool c = false, v = false, u = false;
  for (auto it = outer.rbegin(); it != outer.rend(); ++it) {
    if (it->is("const"))
      c = true;
    if (it->is("volatile"))
      v = true;
    if (it->is("__unaligned"))
      u = true;
    if (it->is("*")) {
      if (!remove_cv(c, v, u) || !actual->ptr() ||
          (!call && actual != actual->plain))
        return false;
      actual = actual->elem;
      c = v = u = false;
      ++stars;
      ++order;
    }
  }
  if (!remove_cv(c, v, u))
    return false;
  if (!name.empty()) {
    if (!call && actual != actual->plain)
      return false;
    auto same_template = [&](const string &actual_name) {
      return declared ? declared->name == actual_name
                      : unqualified(actual_name) == name;
    };
    // [temp.deduct.type] A non-final expansion makes the entire
    // template-argument-list non-deduced. Its template-name can still
    // bind a template template parameter independently.
    bool non_deduced_list =
        nested.size() > 1 &&
        std::ranges::any_of(std::span(nested).first(nested.size() - 1),
                            [](const auto &part) {
                              return !part.empty() && part.back().is("...");
                            });
    auto match_instance = [&](TemplateMatch &candidate, Ty type) {
      auto info = instance(type);
      if (info && head && head->template_params) {
        // Deduce the primary template itself independently of its arguments.
        auto &patterns = parser.ctx.generic.at(info->name);
        auto primary = std::ranges::find_if(
            patterns, [](auto def) { return def->record && !def->partial; });
        if (primary == patterns.end() ||
            !candidate.capture(*head, {(*primary)->placeholder(ty)}))
          return false;
      } else if (!info || !same_template(info->name)) {
        return false;
      }
      ++candidate.order;
      if (non_deduced_list) {
        // Calls check the substituted parameter during overload resolution.
        // A partial specialization instead needs an exact comparison here
        // once its other arguments have supplied their deductions.
        if (def.partial)
          candidate.pending_arguments.push_back(
              {form, arg, candidate.pack_position, {}, slot});
        return true;
      }
      return candidate.template_id(nested, *info, true);
    };
    // Implicit deduction guides for initializer-list constructors
    // receive one expression per initializer-clause.
    if (use == Use::Call && name == "initializer_list" && nested.size() == 1) {
      auto info = instance(actual);
      if (!info || !same_template(info->name))
        return argument(nested[0], {actual});
    }
    if (use != Use::Call || !actual->object() ||
        actual->record->bases.empty() || stars > 1 || array_pattern)
      return match_instance(*this, actual->plain);

    // [temp.deduct.call] Try bases only after direct deduction fails.
    // A failed branch cannot affect the bindings used by a sibling.
    // A matching intermediate class excludes even a more distant base
    // that was reached directly along another inheritance path.
    auto matches = [&](Record *record) {
      if (!parser.ctx.instances.contains(record->type))
        return false;
      auto trial = *this;
      return match_instance(trial, record->type);
    };
    if (matches(actual->record))
      return match_instance(*this, actual->plain);
    vector<Record *> candidates;
    std::unordered_set<Record *> seen;
    auto search = [&](auto &&visit, Record *record) -> void {
      for (auto edge : record->bases) {
        auto base = edge->type->record;
        if (!seen.insert(base).second)
          continue;
        if (!matches(base)) {
          visit(visit, base);
          continue;
        }
        if (std::ranges::any_of(candidates, [&](auto other) {
              return other->offset_to(base, false) != -1;
            }))
          continue;
        std::erase_if(candidates, [&](auto other) {
          return base->offset_to(other, false) != -1;
        });
        candidates.push_back(base);
      }
    };
    search(search, actual->record);
    return candidates.size() == 1 &&
           match_instance(*this, candidates.front()->type);
  }
  for (size_t i = 0; i < outer.size(); ++i)
    if (auto p = parameter_at(outer, i)) {
      // [temp.deduct.call] During CTAD a class template parameter
      // cannot form a forwarding reference. Parameters introduced by
      // the constructor or by a user guide can still be forwarding.
      if (call && rv && !cv && !stars && !array_pattern && lvalue &&
          !p->class_parameter)
        actual = ty.ref(actual);
      return capture(*p, {actual});
    }
  return true;
}
} // namespace cf::front
