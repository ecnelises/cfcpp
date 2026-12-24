#pragma once
#include "base/base.hpp"

namespace cf::front {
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
