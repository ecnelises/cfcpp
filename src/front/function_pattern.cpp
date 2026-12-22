#include "front/match.hpp"
#include <algorithm>

namespace cf::front {
// [temp.deduct.type] A function's return type, parameter types and exception
// specification are independently deducible. Return nullopt for declarators
// handled by the array, member pointer and ordinary type matchers.
std::optional<bool> TemplateMatch::function_pattern(const Tokens &form,
                                                    Ty actual, bool call) {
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
          token.is("__builtin_cfcpp_type"))
        return {};
      if (token.is("("))
        break;
    }
  }
  if (!i || i == form.size())
    return {};
  Parser pattern(parser.ctx, Tokens(form.begin() + i, form.end()));
  auto args = pattern.group("(", ")");
  if (pattern.is("(")) {
    // Parenthesized declarator for a function pointer/reference. A
    // pointer-to-member function also deduces the enclosing class.
    if (args.empty() || !(args.front().is("*") || args.front().is("&") ||
                          args.front().is("&&")))
      return {};
    auto &op = args.front();
    if (op.is("*")) {
      if (call)
        actual = parser.ty.decay(actual);
      if (!actual->ptr())
        return false;
      actual = actual->elem;
    } else if (!call) {
      if (!actual->ref() || op.is("&&") != (actual->k == K::RRef))
        return false;
      actual = actual->elem;
    }
    args = pattern.group("(", ")");
    ++order;
  } else if (pattern.is("[")) {
    return {};
  } else if (call && actual->ptr())
    actual = actual->elem;
  if (actual->k != K::Fn)
    return false;

  bool c = false, v = false;
  while (pattern.is("const") || pattern.is("volatile")) {
    if (pattern.pop().is("const"))
      c = true;
    else
      v = true;
  }
  auto ref = pattern.take("&")    ? K::Ref
             : pattern.take("&&") ? K::RRef
                                  : K::Void;
  if (actual->function_const != c || actual->function_volatile != v ||
      actual->function_ref != ref)
    return false;
  if (pattern.take("noexcept")) {
    if (pattern.is("(")) {
      auto condition = pattern.group("(", ")");
      auto value =
          parser.ctx.literal(form[i].loc, parser.ty[K::Bool], actual->no_throw);
      if (!argument(std::move(condition), {value->type, value}))
        return false;
    } else if (!actual->no_throw)
      return false;
    ++order;
  } else if (actual->no_throw && !call)
    return false;
  if (!pattern.done() && !pattern.is("="))
    return false;
  auto params = split_arguments(args);
  if (params.size() == 1 && params.front().size() == 1 &&
      params.front()[0].is("void"))
    params.clear();
  bool variadic = !params.empty() && params.back().size() == 1 &&
                  params.back().front().is("...");
  if (variadic != actual->variadic)
    return false;
  if (variadic)
    params.pop_back();
  bool expanding = !params.empty() && !params.back().empty() &&
                   params.back().back().is("...");
  if (!expanding && params.size() != actual->params.size())
    return false;
  ++order;
  if (!argument(Tokens(form.begin(), form.begin() + i), {actual->elem}))
    return false;
  vector<TemplateArgument> parameters;
  for (auto type : actual->params)
    parameters.push_back({type});
  return list(params, parameters);
}
} // namespace cf::front
