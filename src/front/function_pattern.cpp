#include "front/function_pattern.hpp"
#include "front/match.hpp"
#include "front/precedence.hpp"
#include "front/type_intrinsic.hpp"
#include <algorithm>

namespace cf::front {
// [dcl.fct] Only the first bound of an array parameter disappears.
// T a[][N] and T (*a)[N] both deduce N from the pointed-to array, while
// a reference to an array retains all of its dimensions.
void adjust_array_parameter(Tokens &form, bool conversion) {
  if (std::ranges::none_of(form, [](auto &t) { return t.is("["); }))
    return;
  int depth = 0;
  for (size_t i = 0; i < form.size(); ++i) {
    auto &t = form[i];
    if (!depth && t.is("="))
      return;
    if (!depth && t.is("[")) {
      if (!i)
        return;
      if (form[i - 1].is(")")) {
        // [temp.deduct.conv] For a non-reference destination remove
        // the reference from P and apply array-to-pointer decay.
        if (!conversion || i < 4 || !form[i - 3].is("(") ||
            !(form[i - 2].is("&") || form[i - 2].is("&&")))
          return;
        form.erase(form.begin() + i - 3, form.begin() + i);
        i -= 3;
      }
      if (form[i - 1].is("...")) {
        size_t end = i + 1;
        int brackets = 1;
        while (end < form.size() && brackets) {
          auto &token = form[end++];
          brackets += int(token.is("[")) - int(token.is("]"));
        }
        if (brackets)
          return;
        i = end - 1;
        continue;
      }
      size_t end = i + 1;
      int brackets = 1;
      while (end < form.size() && brackets) {
        auto &token = form[end++];
        brackets += int(token.is("[")) - int(token.is("]"));
      }
      if (brackets)
        return;
      auto id = parameter_id(form);
      size_t start = id + 1 == i ? id : i;
      auto loc = form[i].loc;
      bool inner = end < form.size() && form[end].is("[");
      Tokens adjusted;
      if (inner)
        adjusted.push_back({Kind::Punct, "(", loc});
      adjusted.push_back({Kind::Punct, "*", loc});
      if (start != i)
        adjusted.push_back(form[start]);
      if (inner)
        adjusted.push_back({Kind::Punct, ")", loc});
      form.erase(form.begin() + start, form.begin() + end);
      form.insert(form.begin() + start, adjusted.begin(), adjusted.end());
      return;
    }
    depth += int(t.is("(") || t.is("<")) - int(t.is(")") || t.is(">")) -
             2 * int(t.is(">>"));
  }
}

// An expansion within the signature of a function pointer or within a
// template-id cannot supply additional parameters to an enclosing call.
bool expands_parameter(const Tokens &form) {
  TemplateNesting nesting;
  for (size_t i = 0; i < form.size(); ++i) {
    const auto &token = form[i];
    if (nesting.top_level()) {
      if (token.is("...") && !(i + 1 < form.size() && form[i + 1].is("[")))
        return true;
      if (token.is("="))
        return false;
    }
    nesting.advance(token, std::span(form).first(i));
  }
  return false;
}

namespace {
struct ParameterRange {
  size_t name;
  size_t begin;
  size_t end;
};

std::optional<ParameterRange> parameter_range(const Template &def) {
  auto name = unqualified(def.name);
  auto &body = def.body;
  size_t pos = 0;
  auto width = 1 + def.conversion_type.size();
  while (pos + width < body.size() &&
         !(body[pos].is(name) && body[pos + width].is("(")))
    ++pos;
  if (pos + width >= body.size())
    return {};
  auto begin = pos + width + 1;
  auto end = begin;
  int depth = 1;
  for (; end < body.size(); ++end) {
    depth += int(body[end].is("(")) - int(body[end].is(")"));
    if (!depth)
      break;
  }
  if (end == body.size())
    return {};
  return ParameterRange{pos, begin, end};
}
} // namespace

// For an instantiated class member, the lookup result is already the
// substituted type. Consult the alias declarators to distinguish V = void
// from V = T when the enclosing specialization supplies T = void.
bool TemplateMatch::substituted_void(const Parser &parser,
                                     std::span<const Token> form) {
  auto depends = [&](std::span<const Token> type) {
    if (!std::ranges::any_of(type, &Token::template_parameter))
      return false;
    // Substitution already checked the arguments. A template-id may
    // still denote void independently of every argument (e.g. void_t).
    if (type.back().is(">") || type.back().is(">>")) {
      string name;
      for (auto &t : type) {
        if (t.is("<"))
          break;
        if (t.template_parameter || !(t.id() || t.is("::")))
          return true;
        name += t.text;
      }
      auto found = parser.type_templates(name, type.front().loc,
                                         Parser::LookupKind::Ordinary);
      if (found.size() == 1 && found.front()->alias_type &&
          fixed_void(parser.ctx, *found.front()->alias_type))
        return false;
    }
    return true;
  };
  if (depends(form))
    return true;
  if (!parser.owner || form.empty() || !form.back().id())
    return false;
  if (form.size() > 1 && (form.size() < 3 || !form[form.size() - 2].is("::") ||
                          !parser.owner->primary_template ||
                          !form[form.size() - 3].is(unqualified(
                              parser.owner->primary_template->name))))
    return false;
  auto it = parser.ctx.declarations.member_patterns.find(parser.owner);
  if (it == parser.ctx.declarations.member_patterns.end())
    return false;
  auto name = form.back().text;
  for (auto pattern = it->second.rbegin(); pattern != it->second.rend();
       ++pattern) {
    if (pattern->variable || pattern->name != name)
      continue;
    if (depends(pattern->type))
      return true;
    if (pattern->type.size() != 1)
      break;
    name = pattern->type.front().text;
  }
  return false;
}

bool TemplateMatch::void_parameter(Context &ctx, const Template &def,
                                   std::span<const Token> form) {
  if (form.empty())
    return false;
  if (form.size() == 1 && form.front().is("void"))
    return true;
  // Only a full, unnamed type-id can qualify. Avoid parsing an unrelated
  // declarator or instantiating a class while examining a candidate.
  if (form.back().is(">") || form.back().is(">>")) {
    auto type = DependentType::parse(ctx, def, form);
    return type && fixed_void(ctx, *type);
  }
  if (form.front().is("decltype")) {
    if (!form.back().is(")") || split_argument_views(form).size() != 1)
      return false;
  } else {
    size_t i = form.front().is("::") ? 1 : 0;
    for (; i < form.size(); i += 2)
      if (!form[i].id() || keyword(form[i].text) ||
          (i + 1 < form.size() && !form[i + 1].is("::")))
        return false;
  }
  if (std::ranges::any_of(form, [&](const Token &token) {
        return token.template_parameter ||
               (token.id() &&
                std::ranges::find(def.params, token.text,
                                  &TemplateParam::name) != def.params.end());
      }))
    return false;
  Parser input(ctx, Tokens(form.begin(), form.end()));
  input.ns = def.scope;
  input.owner = def.friend_class ? def.friend_class : def.owner;
  input.scopes = def.environment;
  try {
    return input.type_start() && input.type_id(true) == ctx.types[K::Void] &&
           input.done() && !substituted_void(input, form);
  } catch (const Error &) {
    return false;
  }
}

void TemplateMatch::normalize_void_parameter(Context &ctx, Template &def) {
  if (def.kind() != TemplateKind::Function)
    return;
  auto range = parameter_range(def);
  if (!range || range->begin == range->end)
    return;
  auto first = def.body.begin() + range->begin;
  auto last = def.body.begin() + range->end;
  auto form = std::span<const Token>(first, last);
  if (form.front().is("[")) {
    Parser input(ctx, Tokens(first, last));
    input.ns = def.scope;
    input.owner = def.friend_class ? def.friend_class : def.owner;
    input.scopes = def.environment;
    DeclarationAttributes attrs;
    input.attributes(&attrs);
    attrs.check(DeclTarget::Automatic);
    form = form.subspan(input.pos);
  }
  if (void_parameter(ctx, def, form))
    def.body.erase(first, last);
}

// A class pack can supply fixed parameters before a deduced member pack.
// Prepare just the parameter list, in the member's own saved environment.
// Return types, constraints and bodies may still depend on both packs.
void Parser::expand_member_parameters(Template &def) {
  if (def.record || def.variable || def.alias ||
      std::ranges::none_of(def.environment,
                           [](const Scope &s) { return !s.packs.empty(); }))
    return;
  auto range = parameter_range(def);
  if (!range)
    return;
  auto first = def.body.begin() + range->begin - 1;
  auto last = def.body.begin() + range->end + 1;
  Parser params(ctx, Tokens(first, last));
  params.scopes = std::move(def.environment);
  params.ns = def.scope;
  params.owner = def.owner;
  params.expand_packs(0, &def);
  def.environment = std::move(params.scopes);
  auto where = def.body.erase(first, last);
  def.body.insert(where, params.tokens.begin(), params.tokens.end());
}

// Keep the saved declaration intact for binding and partial ordering.
// [temp.deduct.funcaddr] An address target also supplies the return
// type. Ordinary calls only use the parameter types for deduction.
std::optional<vector<Tokens>> parameter_forms(const Template &def,
                                              Tokens *result) {
  auto range = parameter_range(def);
  if (!range)
    return {};
  auto [pos, begin, end] = *range;
  auto &body = def.body;
  auto forms =
      split_arguments(Tokens(body.begin() + begin, body.begin() + end));
  for (auto &form : forms) {
    strip_parameter_attributes(form);
    adjust_array_parameter(form);
  }
  if (!result)
    return forms;

  result->clear();
  auto i = end + 1;
  while (i < body.size() && (body[i].is("const") || body[i].is("volatile") ||
                             body[i].is("&") || body[i].is("&&")))
    ++i;
  if (i < body.size() && body[i].is("noexcept")) {
    ++i;
    if (i < body.size() && body[i].is("(")) {
      int nesting = 0;
      do {
        nesting += int(body[i].is("(")) - int(body[i].is(")"));
        ++i;
      } while (i < body.size() && nesting);
    }
  }
  while (i + 1 < body.size() && body[i].is("[") && body[i + 1].is("["))
    i = specifier_end(body, i);
  if (i < body.size() && body[i].is("->")) {
    // Stop at the trailing requires-clause, body or end of declaration.
    int nesting = 0;
    for (++i; i < body.size(); ++i) {
      const auto &t = body[i];
      if (!nesting && (t.is("{") || t.is(";") || t.is("requires") || t.is("=")))
        break;
      nesting += int(t.is("(")) - int(t.is(")"));
      result->push_back(t);
    }
  } else {
    for (size_t j = 0; j < pos;) {
      const auto &t = body[j];
      auto next = specifier_end(body, j);
      if (!t.is("inline") && !t.is("constexpr") && !t.is("consteval") &&
          !t.is("extern") && !t.is("friend") && !t.is("static") &&
          !(t.is("[") && next > j + 1))
        result->insert(result->end(), body.begin() + j, body.begin() + next);
      j = next;
    }
  }
  return forms;
}

namespace {
unsigned cv_qualifiers(const Tokens &form, size_t &pos, bool pointer = false) {
  unsigned cv = 0;
  while (pos < form.size()) {
    if (form[pos].is("const"))
      cv |= 1;
    else if (form[pos].is("volatile"))
      cv |= 2;
    else if (pointer && form[pos].is("__unaligned"))
      cv |= 4;
    else
      break;
    ++pos;
  }
  return cv;
}

// A declarator may be only a tentative interpretation of these tokens.
// Leave incomplete groups and other forms to the ordinary parser.
bool parentheses(const Tokens &form, size_t &pos, Tokens &body) {
  if (pos == form.size() || !form[pos].is("("))
    return false;
  auto start = ++pos;
  int depth = 1;
  while (pos < form.size()) {
    auto &t = form[pos++];
    depth += int(t.is("(")) - int(t.is(")"));
    if (!depth) {
      body.assign(form.begin() + start, form.begin() + pos - 1);
      return true;
    }
  }
  return false;
}

// [dcl.fct] After array adjustment the function type drops only the
// parameter's top-level cv. Retain qualifiers on pointees, references,
// nested template arguments and member function types.
void normalize_parameter_cv(Tokens &form) {
  auto cv = [](const Token &t) { return t.is("const") || t.is("volatile"); };
  if (std::ranges::none_of(form, cv))
    return;
  TemplateNesting nesting;
  vector<size_t> discard;
  for (size_t i = 0; i < form.size(); ++i) {
    auto &t = form[i];
    if (nesting.top_level()) {
      if (t.is("&") || t.is("&&"))
        return;
      if (t.is("*"))
        discard.clear();
      if (cv(t))
        discard.push_back(i);
      if (t.is("(") && !(i && form[i - 1].is("decltype"))) {
        // A pointer to a function or array has its outermost pointer
        // operator inside the parenthesized declarator.
        size_t end = i;
        Tokens group;
        if (parentheses(form, end, group) && end < form.size() &&
            (form[end].is("(") || form[end].is("["))) {
          size_t j = end - 1;
          while (j > i + 1 && cv(form[j - 1]))
            --j;
          if (j > i + 1 && form[j - 1].is("*"))
            form.erase(form.begin() + j, form.begin() + end - 1);
        }
        return;
      }
    }
    nesting.advance(t, std::span(form).first(i));
  }
  for (auto i = discard.rbegin(); i != discard.rend(); ++i)
    form.erase(form.begin() + *i);
}
} // namespace

// Locate the parenthesized declarator in E (&a)[N] or E (*a)[N].
// E can itself be a pointer, pointer-to-member, or dependent class.
// Its declarator operators do not apply to the array as a whole.
size_t array_declarator(const Tokens &form) {
  if (std::ranges::find(form, "[", &Token::text) == form.end())
    return 0;
  TemplateNesting nesting;
  for (size_t i = 0; i + 1 < form.size(); ++i) {
    const auto &t = form[i];
    if (nesting.top_level()) {
      if (t.is("="))
        break;
      if (i && t.is("(") &&
          (form[i + 1].is("*") || form[i + 1].is("&") ||
           form[i + 1].is("&&"))) {
        size_t end = i;
        Tokens group;
        if (parentheses(form, end, group) && end < form.size() &&
            form[end].is("["))
          return i;
      }
    }
    nesting.advance(t, std::span(form).first(i));
  }
  return 0;
}

std::optional<MemberPointerPattern>
MemberPointerPattern::parse(const Tokens &form) {
  if (form.size() < 4 ||
      std::ranges::find(form, "::", &Token::text) == form.end())
    return {};
  // A nested template argument may have its own pointer-to-member.
  // Split at the outermost (rightmost) ptr-operator, leaving any inner
  // declarator intact for the recursive deduction of the member type.
  TemplateNesting nesting;
  size_t start = 0, owner = 0, scope = 0;
  for (size_t i = 0; i + 1 < form.size(); ++i) {
    auto &t = form[i];
    if (nesting.top_level()) {
      if (t.is("="))
        break;
      if (t.id() && i && !form[i - 1].is("::") && !form[i - 1].is("template"))
        start = i;
      if (t.is("::") && i && keyword(form[i - 1].text) && !form[i + 1].is("*"))
        start = i;
      if (t.is("::") && form[i + 1].is("*") && start && start < i) {
        owner = start;
        scope = i;
      }
    }
    nesting.advance(t, std::span(form).first(i));
  }
  if (!scope)
    return {};
  MemberPointerPattern result;
  result.member.assign(form.begin(), form.begin() + owner);
  result.owner.assign(form.begin() + owner, form.begin() + scope);
  size_t pos = scope + 2;
  result.cv.push_back(cv_qualifiers(form, pos, true));
  while (pos < form.size() && form[pos].is("*")) {
    ++pos;
    result.cv.push_back(cv_qualifiers(form, pos, true));
  }
  if (pos < form.size() && (form[pos].is("&") || form[pos].is("&&")))
    result.reference = form[pos++].is("&") ? K::Ref : K::RRef;
  if (pos < form.size() && form[pos].is("...")) {
    result.expansion = true;
    ++pos;
  }
  if (pos < form.size() && form[pos].id())
    ++pos;
  if (pos < form.size() && !form[pos].is("="))
    return {};
  return result;
}

std::optional<FunctionPattern> FunctionPattern::parse(const Tokens &form) {
  int nested = 0;
  size_t i = 0;
  for (; i < form.size(); ++i) {
    auto &token = form[i];
    if (token.is("<"))
      ++nested;
    else if (token.is(">"))
      --nested;
    else if (token.is(">>"))
      nested -= 2;
    else if (!nested) {
      if (token.is("[") || token.is("=") || token.is("decltype") ||
          type_transform(token))
        return {};
      if (token.is("("))
        break;
    }
  }
  if (!i || i == form.size())
    return {};
  FunctionPattern fn;
  fn.result.assign(form.begin(), form.begin() + i);
  if (fn.result.back().is("__vectorcall")) {
    fn.result.pop_back();
    fn.qualifiers.vector_call = true;
  }
  auto at = [&](string_view token) {
    return i < form.size() && form[i].is(token);
  };
  Tokens args;
  if (!parentheses(form, i, args))
    return {};
  if (at("(")) {
    // The group before the parameter list is (*p), (&f) or (C::*m).
    if (!args.empty() && args.front().is("__vectorcall")) {
      fn.qualifiers.vector_call = true;
      args.erase(args.begin());
    }
    if (args.empty())
      return {};
    size_t j = 1;
    if (args[0].is("*"))
      fn.indirection = K::Ptr;
    else if (args[0].is("&") || args[0].is("&&"))
      fn.indirection = args[0].is("&") ? K::Ref : K::RRef;
    else {
      while (j + 1 < args.size() && !(args[j].is("::") && args[j + 1].is("*")))
        ++j;
      if (j + 1 >= args.size())
        return {};
      fn.owner.assign(args.begin(), args.begin() + j);
      fn.indirection = K::Member;
      j += 2;
    }
    fn.pointer_cv = cv_qualifiers(args, j, true);
    if ((fn.indirection == K::Ptr || fn.indirection == K::Member) &&
        j < args.size() && (args[j].is("&") || args[j].is("&&")))
      fn.pointer_reference = args[j++].is("&") ? K::Ref : K::RRef;
    if (j < args.size() && args[j].id())
      ++j;
    if (j != args.size() || !parentheses(form, i, args))
      return {};
  } else if (at("["))
    return {};
  fn.qualifiers.cv = cv_qualifiers(form, i);
  if (at("&") || at("&&"))
    fn.qualifiers.reference = form[i++].is("&") ? K::Ref : K::RRef;
  if (at("noexcept")) {
    ++i;
    fn.no_throw = true;
    if (at("(") &&
        (!parentheses(form, i, fn.exception) || fn.exception.empty()))
      return {};
  }
  if (at("->")) {
    if (fn.result.size() != 1 || !fn.result.front().is("auto"))
      return {};
    fn.result.assign(form.begin() + i + 1, form.end());
    fn.result.erase(parameter_default(fn.result), fn.result.end());
    if (fn.result.empty())
      return {};
  } else if (i != form.size() && !at("="))
    return {};
  auto &params = fn.parameters;
  params = split_arguments(args);
  if (params.size() == 1 && params.front().size() == 1 &&
      params.front()[0].is("void"))
    params.clear();
  if (!params.empty() && params.back().size() == 1 &&
      params.back().front().is("...")) {
    fn.qualifiers.variadic = true;
    params.pop_back();
  }
  for (auto &param : params) {
    adjust_array_parameter(param);
    if (auto id = parameter_id(param); id < param.size())
      param.erase(param.begin() + id);
    normalize_parameter_cv(param);
    if (param.empty())
      return {};
  }
  return fn;
}

// [temp.deduct.call] Try each eligible non-template in isolation. A
// missing or ambiguous result is a non-deduced context, so another
// parameter or a default may still provide the target for [over.over].
bool TemplateMatch::overload_argument(const Parser &use, Tokens form,
                                      Expr arg) {
  if (!any(form))
    return true;
  expand_alias(form);
  auto pattern = FunctionPattern::parse(form);
  if (!pattern || !pattern->has_deducible_parameter(*this))
    return true;

  auto expr = arg->kind == N::Address ? arg->arg() : arg;
  if (use.explicit_template_args.contains(expr))
    return true;
  Overloads candidates;
  auto append = [&](const string &path) {
    auto limit = use.definition_epoch();
    if (use.visible_template(path, limit))
      return false;
    auto set = use.visible_functions(path, limit);
    candidates.insert(candidates.end(), set.begin(), set.end());
    return true;
  };
  if (auto it = use.block_calls.find(expr); it != use.block_calls.end())
    candidates = it->second.functions;
  else if (!append(expr->text))
    return true;
  if (auto it = use.additional_sets.find(expr); it != use.additional_sets.end())
    for (auto &path : it->second)
      if (!append(path))
        return true;

  Ty selected = nullptr;
  for (auto f : candidates) {
    if (f->function_template)
      return true;
    if (f->ctor || f->dtor ||
        (f->implicit_object() && arg->kind != N::MemberAddress) ||
        !parser.eligible(f))
      continue;
    if (f->result->placeholder())
      parser.require_body(f, expr->loc);
    parser.is_noexcept(f);
    auto actual = f->implicit_object() ? parser.member_address_type(*f)
                                       : f->type(parser.ty);
    if (!f->implicit_object() && arg->kind != N::Function)
      actual = parser.ty.ptr(actual);
    if (actual == selected)
      continue;

    // Fixed parts of the signature must also match here. Ordinary
    // deduction can leave that comparison to later overload resolution.
    TemplateMatch trial{parser, def, explicit_count};
    if (!trial.function_pattern(form, actual, Use::Call, true)
             .value_or(false) ||
        !trial.check_arguments(parser.scopes.back()))
      continue;
    if (selected)
      return true;
    selected = actual;
  }
  return !selected || argument(std::move(form), {selected}, Use::Call,
                               arg->kind == N::Function);
}

// [temp.deduct.type] Class, result, parameter types and exception
// specification contribute distinct deductions to the same binding.
std::optional<bool> TemplateMatch::function_pattern(const Tokens &form,
                                                    Ty actual, Use use,
                                                    bool trial) {
  auto part = trial ? Use::Exact : Use::Type;
  auto fn = FunctionPattern::parse(form);
  if (!fn)
    return {};
  // When every occurrence is non-deduced, a conversion to the
  // substituted function pointer is considered by overload resolution.
  if (use == Use::Call && !fn->has_deducible_parameter(*this))
    return true;
  if (!fn->qualifiers.variadic && fn->parameters.size() == 1 &&
      void_parameter(parser.ctx, def, fn->parameters.front()))
    fn->parameters.clear();
  bool call = use == Use::Call || use == Use::Conversion ||
              use == Use::ReferenceConversion;
  if (!call && fn->pointer_reference != K::Void) {
    if (actual->k != fn->pointer_reference)
      return false;
    actual = actual->elem;
  }
  // [temp.deduct.conv] The referred-to function decays only when
  // the destination is not a reference.
  if (use == Use::Conversion &&
      (fn->indirection == K::Ref || fn->indirection == K::RRef))
    fn->indirection = K::Ptr;
  if (fn->indirection == K::Ptr || fn->indirection == K::Member) {
    // [temp.deduct.call] Only a non-reference P adjusts a function
    // argument to a pointer. A conversion destination is already a type.
    if (use == Use::Call && fn->pointer_reference == K::Void)
      actual = parser.ty.decay(actual);
    if (actual->k != fn->indirection)
      return false;
    unsigned cv = unsigned(actual->is_const) |
                  (unsigned(actual->is_volatile) << 1) |
                  (unsigned(actual->is_unaligned) << 2);
    if (!call && cv != fn->pointer_cv)
      return false;
    if (actual->member() &&
        !argument(std::move(fn->owner), {actual->record->type}, part))
      return false;
    actual = actual->elem;
    ++order;
  } else if (fn->indirection != K::Void) {
    if (!call) {
      if (actual->k != fn->indirection)
        return false;
      actual = actual->elem;
    }
    ++order;
  } else if (call && actual->ptr())
    actual = actual->elem;
  if (actual->k != K::Fn)
    return false;
  unsigned cv = unsigned(actual->function_const) |
                (unsigned(actual->function_volatile) << 1);
  if (fn->qualifiers != FunctionQualifiers{cv, actual->function_ref,
                                           actual->variadic,
                                           actual->vector_call})
    return false;
  if (fn->no_throw) {
    if (!fn->exception.empty()) {
      auto value = parser.ctx.literal(form.front().loc, parser.ty[K::Bool],
                                      actual->no_throw);
      if (!argument(std::move(fn->exception), {value->type, value}))
        return false;
    } else if (!actual->no_throw && use != Use::Conversion)
      return false;
    // A potentially throwing pointer destination permits a noexcept
    // result. A dependent exception specification still deduces above.
    ++order;
  } else if (actual->no_throw && !call)
    return false;
  ++order;
  if (!argument(std::move(fn->result), {actual->elem}, part))
    return false;
  vector<TemplateArgument> parameters;
  for (auto type : actual->params)
    parameters.push_back({type});
  return list(fn->parameters, parameters, trial);
}
} // namespace cf::front
