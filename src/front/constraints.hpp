#pragma once
#include "front/token.hpp"
#include <span>

namespace cf::front {
// Split only at the operators that determine satisfaction. In particular,
// nested requires-expressions and template arguments are kept intact.
struct ConstraintForm {
  enum Kind { Atom, All, Any };
  Kind kind = Atom;
  std::span<const Token> tokens;
  vector<ConstraintForm> operands;

  static ConstraintForm parse(std::span<const Token> source, int depth = 0);
};
} // namespace cf::front
