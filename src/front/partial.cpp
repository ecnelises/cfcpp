#include "front/partial.hpp"
#include "front/function_pattern.hpp"
#include "front/match.hpp"
#include "front/type_intrinsic.hpp"
#include <algorithm>

namespace cf::front {
std::partial_ordering order_qualifiers(bool first_const, bool first_volatile,
                                       bool second_const, bool second_volatile,
                                       bool first_unaligned,
                                       bool second_unaligned) {
  auto p =
      int(first_const) + 2 * int(first_volatile) + 4 * int(first_unaligned);
  auto q =
      int(second_const) + 2 * int(second_volatile) + 4 * int(second_unaligned);
  if (p != q && (p & q) == q)
    return std::partial_ordering::less;
  if (p != q && (p & q) == p)
    return std::partial_ordering::greater;
  return std::partial_ordering::equivalent;
}

std::partial_ordering order_references(Ty first, Ty second,
                                       bool compare_category) {
  using Order = std::partial_ordering;
  if (!first->ref() || !second->ref())
    return Order::equivalent;
  auto x = first->k, y = second->k;
  if ((x == y || !compare_category) &&
      first->elem->plain == second->elem->plain) {
    return order_qualifiers(first->elem->is_const, first->elem->is_volatile,
                            second->elem->is_const, second->elem->is_volatile,
                            first->elem->is_unaligned,
                            second->elem->is_unaligned);
  }
  // An rvalue reference to an object is preferred when both bindings
  // are viable. Binding a function lvalue reverses that preference.
  if (!compare_category || x == y)
    return Order::equivalent;
  if (first->elem->k == K::Fn && second->elem->k == K::Fn)
    std::swap(x, y);
  return x == K::RRef ? Order::greater : Order::less;
}
namespace {
// A type parameter in the transformed template stands for a fresh,
// distinct type. Keep it symbolic throughout [temp.deduct.partial] so
// the outcome is independent of the particular call used to instantiate
// the candidate. cv[0] qualifies the base, subsequent entries qualify
// successive pointer layers.
struct Pattern {
  string name;
  bool parameter = false;
  vector<unsigned> cv{0};
  vector<Pattern> arguments;
  K reference = K::Void;
  bool expansion = false;
  bool nondeduced = false;
  FunctionQualifiers function;
  bool trailing_pack = false;
  // Which template parameters were exposed affects deduction of a
  // template name, but never the identity of the completed type.
  size_t defaulted = 0;
  bool fixed_head = false;
  bool operator==(const Pattern &other) const {
    return name == other.name && parameter == other.parameter &&
           cv == other.cv && arguments == other.arguments &&
           reference == other.reference && expansion == other.expansion &&
           nondeduced == other.nondeduced && function == other.function &&
           trailing_pack == other.trailing_pack;
  }

  bool deducible() const {
    if (nondeduced)
      return false;
    if (parameter)
      return true;
    for (auto &arg : arguments)
      if (arg.deducible())
        return true;
    return false;
  }
};

// Retain parameter identity under renaming, including parameters used
// only in a non-deduced expression or nested-name-specifier.
Pattern non_deduced_pattern(const TemplateMatch &match,
                            std::span<const Token> tokens, size_t index) {
  Pattern expression;
  expression.nondeduced = true;
  for (size_t i = 0; i < tokens.size(); ++i) {
    auto &token = tokens[i];
    if (auto p = match.parameter_at(tokens, i)) {
      auto &part = expression.arguments.emplace_back();
      part.parameter = true;
      part.name = p->name;
      if (p->pack)
        part.name += "#" + to_string(index);
      expression.name += "$ ";
    } else
      expression.name += token.text + " ";
  }
  return expression;
}

// [temp.deduct.type] A decltype operand or dependent qualifier does not
// bind its parameters, but as a transformed argument it has a type of its
// own. Retain the spelling and the parameters it uses for both directions
// of the comparison. Leave cv and declarator layers to read_type.
size_t dependent_type(const TemplateMatch &match, const Tokens &form,
                      size_t start, size_t index, Pattern &type) {
  auto at = [&](size_t i, string_view s) {
    return i < form.size() && form[i].is(s);
  };
  size_t i = start;
  if (at(i, "typename"))
    ++i;
  size_t prefix = start;
  if (at(i, "decltype") || (i < form.size() && type_transform(form[i]))) {
    if (!at(++i, "("))
      return start;
    int level = 1;
    while (++i < form.size() && level)
      level += int(at(i, "(")) - int(at(i, ")"));
    if (level)
      return start;
    prefix = i;
  } else {
    if (at(i, "::"))
      ++i;
    if (i >= form.size() || !form[i].id())
      return start;
    ++i;
  }
  for (;;) {
    if (at(i, "<")) {
      int level = 1;
      while (++i < form.size() && level > 0)
        level += int(at(i, "<")) - int(at(i, ">")) - 2 * int(at(i, ">>"));
      if (level)
        return start;
    }
    if (!at(i, "::"))
      break;
    prefix = i;
    if (at(++i, "template"))
      ++i;
    if (i >= form.size() || !form[i].id())
      return start;
    ++i;
  }
  if (prefix == start)
    return start;
  // The final template arguments in a qualified class template-id
  // participate in deduction when the qualifier is non-dependent.
  if (!match.any(std::span(form).subspan(start, prefix - start)))
    return start;
  auto pattern = non_deduced_pattern(
      match, std::span(form).subspan(start, i - start), index);
  type.arguments = std::move(pattern.arguments);
  type.name = std::move(pattern.name);
  type.nondeduced = true;
  return i;
}

// Compare a constant in its converted type. With an auto parameter the
// deduced type distinguishes e.g. X<3> from X<3u>.
std::optional<Pattern> constant_argument(Expr value) {
  if (!value || value->kind != N::Literal || !value->type ||
      (!value->type->integral() && value->type->k != K::Enum))
    return {};
  return Pattern{"$value(" + value->type->plain->name + "=" +
                 to_string(value->bits) + ")"};
}

std::optional<Pattern> fixed_constant(const TemplateMatch &match,
                                      const Template &primary,
                                      const TemplateParam &slot,
                                      const Tokens &form) {
  if (match.any(form))
    return {};
  NormalizedArguments mapped;
  TemplateMatch::Normalizer lexical{match.parser, match.def, &primary, mapped};
  if (!lexical.constant(form, {}, slot))
    return {};
  auto v = slot.pack ? mapped.constant_packs.at(slot.name).back()
                     : mapped.constants.at(slot.name);
  return constant_argument(v->folded);
}

// Project concrete type aliases onto the same structural pattern as
// written template-ids. A specialization can repeat another specialization
// as several arguments, so bound the size as well as the nesting depth.
std::optional<Pattern> concrete_type(const TemplateMatch &match, Ty t,
                                     unsigned depth, size_t &budget) {
  if (!t || depth > 64 || !budget)
    return {};
  --budget;
  Pattern bound;
  if (t->ref()) {
    bound.reference = t->k;
    t = t->elem;
  }
  bound.cv.clear();
  for (;;) {
    bound.cv.push_back(unsigned(t->is_const) | (unsigned(t->is_volatile) << 1) |
                       (unsigned(t->is_unaligned) << 2));
    if (t->k != K::Ptr)
      break;
    t = t->elem;
  }
  if (t->k == K::Auto)
    return {};
  std::reverse(bound.cv.begin(), bound.cv.end());
  auto append = [&](Ty part) {
    auto element = concrete_type(match, part, depth + 1, budget);
    if (!element)
      return false;
    bound.arguments.push_back(std::move(*element));
    return true;
  };
  if (t->deduction)
    bound.name = t->deduction->name;
  else if (t->member()) {
    bound.name = "::*";
    if (!append(t->record->type) || !append(t->elem))
      return {};
  } else if (t->k == K::Fn) {
    bound.name = "()";
    bound.function.cv =
        unsigned(t->function_const) | (unsigned(t->function_volatile) << 1);
    bound.function.reference = t->function_ref;
    bound.function.variadic = t->variadic;
    bound.function.vector_call = t->vector_call;
    if (!append(t->elem))
      return {};
    bound.arguments.push_back(Pattern{t->no_throw ? "true" : "false"});
    for (auto param : t->params) {
      if (!append(param))
        return {};
      auto &arg = bound.arguments.back();
      if (arg.reference == K::Void)
        arg.cv.back() = 0;
    }
  } else if (t->array()) {
    bound.name = "[]";
    // The element is first, followed by the bounds in declarator order.
    bound.arguments.emplace_back();
    while (t->array()) {
      if (!budget || t->count <= 0)
        return {};
      --budget;
      bound.arguments.push_back(Pattern{to_string(t->count)});
      t = t->elem;
    }
    auto element = concrete_type(match, t, depth + 1, budget);
    if (!element)
      return {};
    bound.cv.front() |= std::exchange(element->cv.back(), 0);
    bound.arguments.front() = std::move(*element);
  } else if (auto info = t->object() ? match.instance(t) : nullptr) {
    bound.name = "<>";
    bound.arguments.push_back(Pattern{info->name});
    for (auto &arg : info->args) {
      if (arg.value) {
        auto item = constant_argument(arg.value);
        if (!item || !budget)
          return {};
        --budget;
        bound.arguments.push_back(std::move(*item));
      } else if (!append(arg.type))
        return {};
    }
  } else
    bound.name = t->plain->name;
  return bound;
}

// [temp.deduct.partial] The transformed types retain the identities of
// non-dependent names in the declaring scope. Do not compare the spelling of
// a typedef or a qualified name, or resolve it in the caller's namespace.
size_t fixed_type(const TemplateMatch &match, const Tokens &form, size_t start,
                  Pattern &type) {
  size_t end = start;
  auto arithmetic = [](const Token &t) {
    return t.is("signed") || t.is("unsigned") || t.is("short") ||
           t.is("long") || t.is("int") || t.is("char") || t.is("double");
  };
  if (arithmetic(form[end])) {
    while (end < form.size() &&
           (arithmetic(form[end]) || form[end].object_qualifier()))
      ++end;
    if (end == start + 1 && !form[start].is("signed") &&
        !form[start].is("unsigned") && !form[start].is("long") &&
        !form[start].is("short"))
      return start;
  } else {
    if (form[end].is("typename") || form[end].is("class") ||
        form[end].is("struct") || form[end].is("enum") || form[end].is("union"))
      ++end;
    if (end == form.size() || match.parameter(form[end]))
      return start;
    if (form[end].is("::"))
      ++end;
    for (;;) {
      if (end == form.size() || !form[end].id() || keyword(form[end].text))
        return start;
      ++end;
      if (end == form.size() || !form[end].is("::"))
        break;
      ++end;
    }
    // The template head and its potentially dependent arguments are
    // compared separately below.
    if (end < form.size() && form[end].is("<"))
      return start;
  }
  NormalizedArguments mapped;
  TemplateMatch::Normalizer lexical{match.parser, match.def, nullptr, mapped};
  auto t = lexical.fixed_type(Tokens(form.begin() + start, form.begin() + end),
                              {}, TemplateParam{});
  size_t budget = 65536;
  auto bound = concrete_type(match, t, 0, budget);
  if (!bound)
    return start;
  if (bound->reference == K::Void)
    bound->cv.back() |= type.cv.back();
  type = std::move(*bound);
  return end;
}

std::optional<Pattern> read_type(const TemplateMatch &match, Tokens form,
                                 size_t index, bool outer, int depth = 0);

// [temp.param] Read a default in the primary declaration's scope, then
// substitute previously formed arguments by position. Copying a pattern
// preserves the declarator layers in a default such as U = const T when
// T itself is a pointer, and leaves the candidate's parameters symbolic.
bool complete_arguments(Parser &parser, const Template &primary,
                        vector<Pattern> &args, size_t offset, int depth,
                        size_t count) {
  if (args.size() - offset >= count)
    return true;
  TemplateMatch lexical{parser, primary};
  // Chained defaults can duplicate earlier arguments at every step.
  // Bound the size of the projected tree before making a copy.
  size_t budget = 65536;
  auto charge = [&](auto &&visit, const Pattern &p, int level) -> bool {
    if (level > 64 || !budget)
      return false;
    --budget;
    for (auto &part : p.arguments)
      if (!visit(visit, part, level + 1))
        return false;
    return true;
  };
  auto substitute = [&](auto &&visit, Pattern &p, int level) -> bool {
    if (level > 64)
      return false;
    if (!p.parameter) {
      for (auto &part : p.arguments)
        if (!visit(visit, part, level + 1))
          return false;
      return true;
    }
    auto it = std::ranges::find(primary.params, p.name, &TemplateParam::name);
    // A nested template head can also refer to parameters of the
    // enclosing candidate. Leave those symbolic in the resulting type.
    if (it == primary.params.end())
      return false;
    if (size_t(it - primary.params.begin()) >= count)
      return true;
    auto index = offset + size_t(it - primary.params.begin());
    if (index >= args.size())
      return false;
    const auto &bound = args[index];
    if (!charge(charge, bound, level) ||
        (bound.reference != K::Void && p.cv.size() > 1))
      return false;
    Pattern result = bound;
    if (result.reference == K::Void)
      result.cv.back() |= p.cv.front();
    result.cv.insert(result.cv.end(), p.cv.begin() + 1, p.cv.end());
    if (p.reference != K::Void && result.reference != K::Ref)
      result.reference = p.reference;
    p = std::move(result);
    return true;
  };
  for (size_t i = args.size() - offset; i < count; ++i) {
    auto &param = primary.params[i];
    if (param.pack)
      break;
    if (!param.has_default())
      return false;
    auto form = param.default_tokens(primary);
    std::optional<Pattern> value;
    if (!param.type && !param.template_params)
      value = fixed_constant(lexical, primary, param, form);
    if (!value) {
      if (!param.type && !param.template_params && form.size() > 1)
        value = non_deduced_pattern(lexical, form, 0);
      else
        value = read_type(lexical, std::move(form), 0, false, depth + 1);
    }
    if (!value || !substitute(substitute, *value, depth + 1))
      return false;
    args.push_back(std::move(*value));
  }
  return true;
}

std::optional<Pattern> function_type(const TemplateMatch &match,
                                     FunctionPattern fn, size_t index,
                                     bool outer, int depth) {
  auto read = [&](Tokens tokens, bool parameter = false) {
    return read_type(match, std::move(tokens), index, parameter, depth + 1);
  };
  Pattern type{"()"};
  type.function = fn.qualifiers;
  auto result = read(std::move(fn.result));
  if (!result)
    return {};
  type.arguments.push_back(std::move(*result));
  if (fn.exception.empty())
    type.arguments.push_back(Pattern{fn.no_throw ? "true" : "false"});
  else {
    auto test = read(std::move(fn.exception));
    if (!test)
      return {};
    type.arguments.push_back(std::move(*test));
  }
  for (auto &tokens : fn.parameters) {
    if (type.trailing_pack)
      return {};
    type.trailing_pack = tokens.back().is("...");
    if (type.trailing_pack)
      tokens.pop_back();
    // The innermost expansion owns the pack index. In particular,
    // F<R(A...)> at two different parameter positions names one pack.
    auto arg = read_type(match, std::move(tokens),
                         type.trailing_pack ? 0 : index, true, depth + 1);
    if (!arg)
      return {};
    // Parameter types in a function type lose their top-level cv.
    if (arg->reference == K::Void)
      arg->cv.back() = 0;
    type.arguments.push_back(std::move(*arg));
  }
  if (fn.indirection == K::Member) {
    auto owner = read(std::move(fn.owner));
    if (!owner)
      return {};
    Pattern pointer{"::*"};
    pointer.arguments.push_back(std::move(*owner));
    pointer.arguments.push_back(std::move(type));
    pointer.cv.front() = fn.pointer_cv;
    pointer.reference = fn.pointer_reference;
    return pointer;
  }
  if (fn.indirection == K::Ptr || (outer && fn.indirection == K::Void)) {
    type.cv.push_back(fn.pointer_cv);
    type.reference = fn.pointer_reference;
  } else
    type.reference = fn.indirection;
  return type;
}

std::optional<Pattern> read_type(const TemplateMatch &match, Tokens form,
                                 size_t index, bool outer, int depth) {
  if (depth > 64 || form.empty())
    return {};
  auto primary = match.expand_alias(form);
  if (outer)
    adjust_array_parameter(form);
  if (auto fn = FunctionPattern::parse(form))
    return function_type(match, std::move(*fn), index, outer, depth);
  // A member pointer binds its class separately from its member type.
  // M is a possible function type, as in the general pattern M C::*.
  if (auto part = MemberPointerPattern::parse(form)) {
    auto owner =
        read_type(match, std::move(part->owner), index, false, depth + 1);
    auto member =
        read_type(match, std::move(part->member), index, false, depth + 1);
    if (!owner || !member)
      return {};
    Pattern pointer{"::*"};
    pointer.cv = std::move(part->cv);
    pointer.reference = part->reference;
    pointer.expansion = part->expansion;
    pointer.arguments.push_back(std::move(*owner));
    pointer.arguments.push_back(std::move(*member));
    return pointer;
  }
  Pattern type;
  const vector<TemplateParam> *head = primary ? &primary->params : nullptr;
  const TemplateParam *formal = nullptr;
  auto start = outer ? array_declarator(form) : 0;
  if (start) {
    auto element = read_type(match, Tokens(form.begin(), form.begin() + start),
                             index, false, depth + 1);
    if (!element)
      return {};
    type = std::move(*element);
  }
  for (size_t i = start; i < form.size(); ++i) {
    auto &token = form[i];
    if (type.name.empty() && !token.is("const") && !token.is("volatile") &&
        !token.is("__unaligned")) {
      auto end = dependent_type(match, form, i, index, type);
      if (end == i)
        end = fixed_type(match, form, i, type);
      if (end != i) {
        i = end - 1;
        continue;
      }
    }
    if (type.reference != K::Void && token.object_qualifier())
      continue;
    if (token.is("const"))
      type.cv.back() |= 1;
    else if (token.is("volatile"))
      type.cv.back() |= 2;
    else if (token.is("__unaligned"))
      type.cv.back() |= 4;
    else if (token.is("*"))
      type.cv.push_back(0);
    else if (token.is("&") || token.is("&&")) {
      if (type.reference != K::Ref)
        type.reference = token.is("&") ? K::Ref : K::RRef;
    } else if (token.is("...") && outer)
      type.expansion = true;
    else if (token.is("=") && outer)
      break;
    else if (token.is("(") && outer && i + 1 < form.size() &&
             (form[i + 1].is("&") || form[i + 1].is("&&") ||
              form[i + 1].is("*"))) {
      // Treat the element and each bound as independent components.
      // Keep the reference and top-level cv outside the array pattern.
      if (type.name.empty())
        return {};
      ++i;
      K ref = form[i].is("*") ? K::Void : form[i].is("&") ? K::Ref : K::RRef;
      ++i;
      if (i < form.size() && form[i].id())
        ++i;
      if (i + 1 >= form.size() || !form[i].is(")") || !form[i + 1].is("["))
        return {};
      Pattern array;
      array.name = "[]";
      array.reference = ref;
      array.cv.back() = std::exchange(type.cv.back(), 0);
      if (ref == K::Void)
        array.cv.push_back(0);
      array.arguments.push_back(std::move(type));
      while (i + 1 < form.size() && form[i + 1].is("[")) {
        if (i + 3 >= form.size() || !form[i + 3].is("]"))
          return {};
        auto bound = read_type(match, {form[i + 2]}, index, false, depth + 1);
        if (!bound)
          return {};
        array.arguments.push_back(std::move(*bound));
        i += 3;
      }
      type = std::move(array);
    } else if (!outer && form.size() == 1 && token.kind == Kind::Number)
      type.name = token.text;
    else if (token.is("<")) {
      if (type.name.empty() || (type.parameter && !head))
        return {};
      // [temp.deduct.type] In TT<T> both TT and T are independently
      // deducible. Represent the template name as the first component of
      // every template-id, so it shares a binding with a bare TT elsewhere.
      Pattern name{primary ? primary->name : std::move(type.name)};
      name.parameter = std::exchange(type.parameter, false);
      type.name = "<>";
      type.arguments.push_back(std::move(name));
      Tokens nested;
      int level = 1;
      while (++i < form.size()) {
        auto t = form[i];
        level += int(t.is("<")) - int(t.is(">")) - 2 * int(t.is(">>"));
        if (level < 0)
          return {};
        if (level == 0) {
          if (t.is(">>")) {
            t.text = ">";
            nested.push_back(std::move(t));
          }
          break;
        }
        nested.push_back(std::move(t));
      }
      if (level != 0)
        return {};
      for (auto &arg : split_arguments(nested)) {
        if (type.trailing_pack || arg.empty())
          return {};
        type.trailing_pack = arg.back().is("...");
        if (type.trailing_pack)
          arg.pop_back();
        if (arg.empty())
          return {};
        size_t position = type.trailing_pack ? 0 : index;
        // [temp.deduct.type] Only a parameter named directly as a
        // constant template argument can be deduced from that argument.
        // Use the declared slot to distinguish e.g. sizeof(T) + 1 from
        // type declarators and template-ids, independent of the operators.
        const TemplateParam *slot = nullptr;
        if (head && !head->empty())
          slot =
              &(*head)[std::min(type.arguments.size() - 1, head->size() - 1)];
        if (slot && slot->template_params && !match.parameter(arg.front())) {
          // Resolve a fixed template in the declaration's lexical scope.
          // Its identity has to agree with the head of a separate TT<T>.
          NormalizedArguments mapped;
          TemplateMatch::Normalizer normalize{match.parser, match.def, primary,
                                               mapped};
          arg = normalize.project(arg, {}, slot);
        }
        if (slot && !slot->type && !slot->template_params) {
          if (primary) {
            if (auto item = fixed_constant(match, *primary, *slot, arg)) {
              type.arguments.push_back(std::move(*item));
              continue;
            }
          }
          if (arg.size() > 1) {
            type.arguments.push_back(non_deduced_pattern(match, arg, position));
            continue;
          }
        }
        auto item = read_type(match, arg, position, false, depth + 1);
        if (!item) {
          // Without a known head, require an unambiguous arithmetic
          // expression before falling back to a non-deduced argument.
          if (arg.size() < 2)
            return {};
          for (auto &tok : arg) {
            if (auto param = match.parameter(tok)) {
              if (param->type || param->template_params)
                return {};
            } else if (tok.kind != Kind::Number && tok.text != "+" &&
                       tok.text != "-" && tok.text != "*" && tok.text != "/" &&
                       tok.text != "%" && tok.text != "&" && tok.text != "|" &&
                       tok.text != "^" && tok.text != "<<" &&
                       tok.text != ">>" && tok.text != "(" && tok.text != ")")
              return {};
          }
          item = non_deduced_pattern(match, arg, position);
        }
        type.arguments.push_back(std::move(*item));
      }
      if (!type.trailing_pack && head) {
        auto written = type.arguments.size();
        if (formal) {
          type.fixed_head = head->empty() || !head->back().pack;
          if (written - 1 < head->size() && !(*head)[written - 1].pack) {
            auto lexical = formal->parameter_head(token.loc);
            lexical.params.insert(lexical.params.end(),
                                  match.def.params.begin(),
                                  match.def.params.end());
            if (!complete_arguments(match.parser, lexical, type.arguments, 1,
                                    depth, head->size()))
              return {};
          }
        } else if (primary &&
                   !complete_arguments(match.parser, *primary, type.arguments,
                                       1, depth, head->size()))
          return {};
        type.defaulted = type.arguments.size() - written;
      }
    } else if (token.is("::")) {
      if (type.parameter || !type.arguments.empty())
        return {};
      type.name += "::";
    } else if (auto param = match.parameter_at(form, i)) {
      if (!type.name.empty() || (!param->type && outer))
        return {};
      if (param->template_params) {
        head = &*param->template_params;
        formal = param;
      }
      type.parameter = true;
      type.name = token.text;
      if (param->pack)
        type.name += "#" + to_string(index);
    } else if (token.id() && !token.is("decltype") && !token.is("auto")) {
      if (type.name.empty() || type.name.ends_with("::"))
        type.name += token.text;
      else if (keyword(token.text))
        type.name += " " + token.text;
      else if (!outer || (i + 1 < form.size() && !form[i + 1].is("=")))
        return {};
      // Otherwise this is the parameter's declarator-id.
    } else
      return {};
  }
  if (type.name.empty())
    return {};
  // [dcl.fct] An alias can hide the outer array or function declarator
  // from the earlier syntactic adjustment. Pointers and references to
  // either type remain intact.
  if (outer && type.reference == K::Void && type.cv.size() == 1) {
    if (type.name == "()")
      type.cv.push_back(0);
    else if (type.name == "[]") {
      if (type.arguments.size() == 2) {
        auto element = std::move(type.arguments.front());
        element.cv.back() |= type.cv.front();
        element.expansion = type.expansion;
        type = std::move(element);
      } else
        type.arguments.erase(type.arguments.begin() + 1);
      type.cv.push_back(0);
    }
  }
  return type;
}

struct Signature {
  vector<Pattern> params;
  bool pack = false;
};

std::optional<Signature> signature(Parser &parser, const Template &def,
                                   size_t count, bool address) {
  if (!def.conversion_type.empty()) {
    // [temp.deduct.partial] For conversion function templates it is the
    // conversion-type-id that determines which pattern is more specialized.
    TemplateMatch match{parser, def};
    auto type = read_type(match, def.conversion_type, 0, true);
    if (!type)
      return {};
    return Signature{{std::move(*type)}};
  }
  Tokens result_form;
  auto parsed = parameter_forms(def, address ? &result_form : nullptr);
  if (!parsed)
    return {};
  auto &forms = *parsed;
  Signature result;
  result.pack = expands_parameter_list(forms);
  if (!result.pack && count > forms.size())
    return {};
  TemplateMatch match{parser, def};
  if (address) {
    auto type = read_type(match, std::move(result_form), 0, true);
    if (!type)
      return {};
    result.params.push_back(std::move(*type));
  }
  for (size_t i = 0; i < count; ++i) {
    auto slot = std::min(i, forms.size() - 1);
    auto type = read_type(match, forms[slot], i - slot, true);
    if (!type)
      return {};
    result.params.push_back(std::move(*type));
  }
  return result;
}

struct PatternBindings {
  Map<Pattern> types;
  Map<size_t> lengths;

  // An empty trailing expansion still deduces a pack. Record the length
  // independently of its elements so a later occurrence cannot extend
  // or shorten it. Nested expansions have their own lengths.
  bool expansion(const Pattern &p, size_t count) {
    if (p.nondeduced)
      return true;
    if (p.parameter && p.name.contains('#')) {
      auto [it, added] = lengths.try_emplace(p.name, count);
      return added || it->second == count;
    }
    auto fixed = p.arguments.size() - size_t(p.trailing_pack);
    for (size_t i = 0; i < fixed; ++i)
      if (!expansion(p.arguments[i], count))
        return false;
    return true;
  }
  bool bound(const Pattern &p) const {
    if (p.parameter) {
      auto empty = lengths.find(p.name);
      return types.contains(p.name) ||
             (empty != lengths.end() && !empty->second);
    }
    for (auto &arg : p.arguments)
      if (!bound(arg))
        return false;
    return true;
  }
};

// Deduce parameter from argument. Repeated occurrences in one signature
// must agree. The invented types of a transformed argument are never bound.
bool deduce(const Pattern &parameter, Pattern argument,
            PatternBindings &bindings, size_t element = 0) {
  // Within a template-id a bare type parameter can bind a reference
  // type. An explicitly written reference is matched and stripped, so
  // both occurrences of T in Pair<T &, T> agree on the same binding.
  bool bare = parameter.parameter && parameter.reference == K::Void &&
              parameter.cv.size() == 1 && !parameter.cv.front();
  if (parameter.cv.size() > argument.cv.size() ||
      (!bare && parameter.reference != argument.reference))
    return false;
  if (parameter.reference != K::Void)
    argument.reference = K::Void;
  for (size_t i = parameter.cv.size() - 1; i; --i) {
    if (parameter.cv[i] != argument.cv.back())
      return false;
    argument.cv.pop_back();
  }
  if (parameter.parameter) {
    unsigned required = parameter.cv.front();
    if ((argument.cv.back() & required) != required)
      return false;
    argument.cv.back() &= ~required;
    auto name = parameter.name;
    if (element && name.contains('#'))
      name = name.substr(0, name.find('#') + 1) + to_string(element);
    auto [it, inserted] = bindings.types.try_emplace(name, argument);
    return inserted || it->second == argument;
  }
  if (parameter.nondeduced)
    return true;
  if (argument.parameter || parameter.name != argument.name ||
      argument.cv.size() != 1 || argument.cv.front() != parameter.cv.front() ||
      argument.function != parameter.function)
    return false;
  auto fixed = parameter.arguments.size() - size_t(parameter.trailing_pack);
  auto supplied = argument.arguments.size() - size_t(argument.trailing_pack);
  // A template template parameter can expose only a prefix of the
  // arguments. An invented fixed-arity head can supply that prefix,
  // whereas a variadic head cannot establish a longer fixed list.
  // For a concrete template, only discard actual default arguments.
  if (parameter.name == "<>" && !parameter.trailing_pack &&
      parameter.arguments.front().parameter && fixed < supplied &&
      !argument.trailing_pack &&
      (argument.fixed_head || supplied - fixed <= argument.defaulted)) {
    argument.arguments.resize(fixed);
    supplied = fixed;
  }
  // [temp.deduct.type] A fixed parameter cannot consume the invented
  // pack of the transformed argument, even when the eventual call has
  // exactly the right arity. Each pack element has an independent type.
  if (fixed > supplied || (!parameter.trailing_pack &&
                           (argument.trailing_pack || fixed < supplied)))
    return false;
  for (size_t i = 0; i < fixed; ++i)
    if (!deduce(parameter.arguments[i], std::move(argument.arguments[i]),
                bindings, element))
      return false;
  if (parameter.trailing_pack &&
      !bindings.expansion(parameter.arguments.back(),
                          argument.arguments.size() - fixed))
    return false;
  for (size_t i = fixed; i < argument.arguments.size(); ++i)
    if (!deduce(parameter.arguments.back(), std::move(argument.arguments[i]),
                bindings, i - fixed))
      return false;
  return true;
}

bool accepts(const Signature &parameters, const Signature &arguments) {
  PatternBindings bindings;
  for (size_t i = 0; i < parameters.params.size(); ++i) {
    auto p = parameters.params[i], a = arguments.params[i];
    if (a.expansion && !p.expansion)
      return false;
    auto pr = p.reference, ar = a.reference;
    auto pc = p.cv.back(), ac = a.cv.back();
    p.cv.back() = a.cv.back() = 0;
    p.reference = a.reference = K::Void;
    p.expansion = a.expansion = false;
    if (!deduce(p, a, bindings))
      return false;
    if (pr == K::Void || ar == K::Void)
      continue;
    PatternBindings reverse;
    if (deduce(a, p, reverse)) {
      if (pr != ar) {
        if (pr == K::Ref)
          return false;
      } else if (pc != ac && (pc & ac) == ac)
        return false;
    }
  }
  // [temp.deduct.partial] Even a parameter used only in a non-deduced
  // context is used. It must have obtained a binding elsewhere.
  for (auto &p : parameters.params)
    if (!bindings.bound(p))
      return false;
  return true;
}

// Establish a one-to-one mapping from the types in the original
// declarations. Partial deduction itself strips references and top-level
// cv-qualifiers, which would conflate a reference with a value parameter.
struct Correspondence {
  const Template &first, &second;
  vector<size_t> position;
  vector<bool> used;
  bool reversed;

  bool same(const Pattern &a, const Pattern &b, bool outer = false) {
    if (a.reference != b.reference || a.cv.size() != b.cv.size() ||
        a.expansion != b.expansion || a.parameter != b.parameter ||
        a.nondeduced != b.nondeduced || a.function != b.function ||
        a.trailing_pack != b.trailing_pack ||
        a.arguments.size() != b.arguments.size())
      return false;
    for (size_t i = 0; i < a.cv.size(); ++i)
      if (!(outer && a.reference == K::Void && i + 1 == a.cv.size()) &&
          a.cv[i] != b.cv[i])
        return false;
    if (a.parameter) {
      auto index = [](const Template &def, const string &name) -> size_t {
        auto id = name.substr(0, name.find('#'));
        return std::ranges::find(def.params, id, &TemplateParam::name) -
               def.params.begin();
      };
      size_t x = index(first, a.name), y = index(second, b.name);
      if (x >= position.size() || y >= used.size() || (!reversed && x != y))
        return false;
      if (position[x] != position.size())
        return position[x] == y;
      if (used[y])
        return false;
      position[x] = y;
      used[y] = true;
      return true;
    }
    if (a.name != b.name)
      return false;
    for (size_t i = 0; i < a.arguments.size(); ++i)
      if (!same(a.arguments[i], b.arguments[i]))
        return false;
    return true;
  }
};
} // namespace

// [temp.deduct.type] If a function type mentions template parameters
// only in non-deduced contexts, the call supplies no deductions from
// this argument. Use the same decomposition as partial ordering so that
// aliases, member classes and exception specifications agree.
bool FunctionPattern::has_deducible_parameter(
    const TemplateMatch &match) const {
  auto type = function_type(match, *this, 0, true, 0);
  return !type || type->deducible();
}

bool TemplateMatch::has_deducible_parameter(const Tokens &form) const {
  // Unsupported patterns still go through structural deduction.
  auto type = read_type(*this, form, pack_position, true);
  return !type || type->deducible();
}

bool constraint_parameters(Parser &parser, const Template &first,
                           const Template &second, vector<size_t> *reorder) {
  size_t n = first.params.size();
  if (n != second.params.size())
    return false;
  auto a = parameter_forms(first), b = parameter_forms(second);
  if (!a || !b || a->size() != b->size())
    return false;
  if (reorder)
    std::ranges::reverse(*b);
  Correspondence mapping{first, second, vector<size_t>(n, n), vector<bool>(n),
                         reorder != nullptr};
  TemplateMatch left{parser, first}, right{parser, second};
  for (size_t i = 0; i < a->size(); ++i) {
    auto x = read_type(left, (*a)[i], 0, true);
    auto y = read_type(right, (*b)[i], 0, true);
    if (x && y) {
      if (!mapping.same(*x, *y, true))
        return false;
    } else {
      // Some declarators cannot yet be represented structurally. For
      // ordinary candidates compare their dependent tokens by position.
      if (reorder)
        return false;
      auto spelling = [](Tokens tokens, const Template &t) {
        tokens.erase(parameter_default(tokens), tokens.end());
        auto id = parameter_id(tokens);
        if (id < tokens.size())
          tokens.erase(tokens.begin() + id);
        for (auto &token : tokens)
          for (size_t j = 0; j < t.params.size(); ++j)
            if (token.text == t.params[j].name)
              token.text = "$" + to_string(j);
        return render(tokens, true);
      };
      if (spelling((*a)[i], first) != spelling((*b)[i], second))
        return false;
    }
  }
  if (!first.conversion_type.empty() || !second.conversion_type.empty()) {
    auto x = read_type(left, first.conversion_type, 0, true);
    auto y = read_type(right, second.conversion_type, 0, true);
    if (!x || !y || !mapping.same(*x, *y))
      return false;
  }
  if (!reorder)
    return equivalent_parameters(first.params, second.params);
  // Every parameter must occur in a deducible position. Consequently
  // these occurrences determine the permutation without searching.
  vector<TemplateParam> permuted;
  for (auto index : mapping.position) {
    if (index == n)
      return false;
    permuted.push_back(second.params[index]);
  }
  if (!equivalent_parameters(first.params, permuted))
    return false;
  *reorder = std::move(mapping.position);
  return true;
}

namespace {
// [temp.spec.partial.order] Compare the template-ids inside the two
// invented parameter types. These arguments retain cv and reference
// qualifiers that would be discarded for a by-value function parameter.
struct Arguments {
  const Template &def;
  bool pack = !def.pattern.empty() && !def.pattern.back().empty() &&
              def.pattern.back().back().is("...");
  size_t fixed = def.pattern.size() - size_t(pack);
  vector<Pattern> completed;

  bool complete(Parser &parser, const Template &primary) {
    if (pack || fixed >= primary.params.size())
      return true;
    vector<Pattern> items;
    for (size_t i = 0; i < fixed; ++i) {
      auto item = at(parser, i);
      if (!item)
        return false;
      items.push_back(std::move(*item));
    }
    if (!complete_arguments(parser, primary, items, 0, 0,
                            primary.params.size()))
      return false;
    fixed = items.size();
    completed = std::move(items);
    return true;
  }

  std::optional<Pattern> at(Parser &parser, size_t i) const {
    if (!completed.empty())
      return completed[i];
    auto tokens = def.pattern[std::min(i, fixed)];
    if (i >= fixed)
      tokens.pop_back();
    auto type = read_type(TemplateMatch{parser, def}, std::move(tokens),
                          i >= fixed ? i - fixed : 0, false);
    if (!type)
      return {};
    auto dependent = [](auto &&visit, const Pattern &p) -> bool {
      if (p.nondeduced)
        return true;
      for (auto &arg : p.arguments)
        if (visit(visit, arg))
          return true;
      return false;
    };
    if (dependent(dependent, *type))
      return {};
    return type;
  }
};

std::optional<bool> accepts(Parser &parser, const Arguments &p,
                            const Arguments &a) {
  // [temp.deduct.type] An expansion in A cannot fill a fixed slot in P.
  // An extra expansion in A without a corresponding parameter is ignored.
  if (p.fixed > a.fixed || (!p.pack && p.fixed < a.fixed))
    return false;
  PatternBindings bindings;
  auto count = a.fixed + size_t(p.pack && a.pack);
  for (size_t i = 0; i < count; ++i) {
    auto param = p.at(parser, i);
    auto argument = a.at(parser, i);
    if (!param || !argument)
      return {};
    if (!deduce(*param, std::move(*argument), bindings))
      return false;
  }
  return true;
}
} // namespace

std::optional<std::partial_ordering>
order_specializations(Parser &parser, const Template &primary,
                      const Template &first, const Template &second) {
  Arguments a{first}, b{second};
  if (!a.complete(parser, primary) || !b.complete(parser, primary))
    return {};
  auto left = accepts(parser, b, a), right = accepts(parser, a, b);
  if (!left || !right)
    return {};
  if (*left != *right)
    return *left ? std::partial_ordering::greater : std::partial_ordering::less;
  if (!*left)
    return std::partial_ordering::unordered;
  if (a.pack != b.pack)
    return a.pack ? std::partial_ordering::less
                  : std::partial_ordering::greater;
  return std::partial_ordering::equivalent;
}

std::optional<std::partial_ordering>
order_call_templates(Parser &parser, const Template &first,
                     const Template &second, size_t arguments, bool reverse,
                     bool address) {
  auto a = signature(parser, first, arguments, address);
  auto b = signature(parser, second, arguments, address);
  if (!a || !b)
    return {};
  if (reverse)
    std::ranges::reverse(b->params);
  bool left = accepts(*b, *a), right = accepts(*a, *b);
  if (!left && !right)
    return std::partial_ordering::unordered;
  if (left != right)
    return left ? std::partial_ordering::greater : std::partial_ordering::less;
  if (a->pack != b->pack)
    return a->pack ? std::partial_ordering::less
                   : std::partial_ordering::greater;
  return std::partial_ordering::equivalent;
}
} // namespace cf::front
