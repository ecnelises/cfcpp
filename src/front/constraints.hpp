#pragma once
#include "front/token.hpp"
#include <span>

namespace cf::front {
struct Template;
struct TemplateParam;
struct MemberConstraint;
bool type_concept_head(std::span<const TemplateParam> head);
Template member_constraint_pattern(const Loc &loc,
                                   const MemberConstraint &entry);

// Split only at the operators that determine satisfaction. In particular,
// nested requires-expressions and template arguments are kept intact.
struct ConstraintForm {
  enum Kind { Atom, All, Any };
  Kind kind = Atom;
  std::span<const Token> tokens;
  vector<ConstraintForm> operands;
  // Index of a top-level logical fold ellipsis, before pack substitution.
  size_t fold = std::dynamic_extent;

  static ConstraintForm parse(std::span<const Token> source, int year,
                              int depth = 0);
  static vector<size_t> unexpanded_packs(const Template &def,
                                         std::span<const Token> operand);
};
} // namespace cf::front
