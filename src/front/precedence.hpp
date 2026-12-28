#pragma once
#include "front/token.hpp"
#include <span>

namespace cf::front {
// A literal or the closing parenthesis of an expression such as sizeof(T)
// cannot introduce a template argument list. Preserve operator()<...>.
inline bool template_opener(std::span<const Token> prefix) {
  if (prefix.empty())
    return false;
  auto &last = prefix.back();
  if (last.is(":]")) {
    int depth = 1;
    for (size_t i = prefix.size() - 1; i > 0; --i) {
      if (prefix[i - 1].is(":]"))
        ++depth;
      else if (prefix[i - 1].is("[:")) {
        if (--depth == 0)
          return i >= 2 && prefix[i - 2].is("template");
      }
    }
    return false;
  }
  return (last.id() && !last.is("operator")) || last.is("]") ||
         (last.is(")") && prefix.size() >= 3 &&
          prefix[prefix.size() - 3].is("operator"));
}

// [temp.names] A comparison or shift in a balanced group cannot
// open or close an enclosing template argument list. Only at the
// outer level can a comma, ellipsis or '=' belong to this list.
struct TemplateNesting {
  int groups = 0, angles = 0;
  bool top_level() const { return !groups && !angles; }

  void advance(const Token &t, std::span<const Token> prefix) {
    if (t.is("(") || t.is("[") || t.is("{") || t.is("[:"))
      ++groups;
    else if (t.is(")") || t.is("]") || t.is("}") || t.is(":]"))
      --groups;
    else if (!groups) {
      if (t.is("<") && template_opener(prefix))
        ++angles;
      else if (angles && (t.is(">") || t.is(">>")))
        angles -= t.is(">>") && angles > 1 ? 2 : 1;
    }
  }
};

constexpr int precedence(string_view op) {
  if (op == ",")
    return 1;
  if (op == "=" || op == "+=" || op == "-=" || op == "*=" || op == "/=" ||
      op == "%=" || op == "&=" || op == "|=" || op == "^=" || op == "<<=" ||
      op == ">>=" || op == "?")
    return 2;
  if (op == "||")
    return 3;
  if (op == "&&")
    return 4;
  if (op == "|")
    return 5;
  if (op == "^")
    return 6;
  if (op == "&")
    return 7;
  if (op == "==" || op == "!=")
    return 8;
  if (op == "<" || op == "<=" || op == ">" || op == ">=")
    return 9;
  if (op == "<=>")
    return 10;
  if (op == "<<" || op == ">>")
    return 11;
  if (op == "+" || op == "-")
    return 12;
  if (op == "*" || op == "/" || op == "%")
    return 13;
  if (op == ".*" || op == "->*")
    return 14;
  return 0;
}
} // namespace cf::front
