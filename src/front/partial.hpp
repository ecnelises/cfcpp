#pragma once
#include "front/ast.hpp"
#include <compare>

namespace cf::front {
class Parser;
// [over.ics.rank] Binding a reference to a cv-qualified version of the
// same type is an exact match. Compare qualifications only between two
// reference bindings, not between a reference and a value parameter.
inline int standard_rank(int rank, Expr argument, Ty parameter) {
  if (rank == 1 && argument->type && parameter->ref() &&
      argument->type->plain == parameter->elem->plain)
    return 0;
  return rank;
}
std::partial_ordering order_references(Ty first, Ty second,
                                       bool compare_category = true);

// [temp.func.order] A constraint tie-break requires corresponding
// function parameters. For one reversed candidate, record the ordering
// of its template parameters that makes the signatures correspond.
bool constraint_parameters(Parser &parser, const Template &first,
                           const Template &second,
                           vector<size_t> *reorder = nullptr);

// nullopt identifies a declarator whose dependent components cannot be
// represented by the structural comparison. Unordered means that deduction
// actually failed in both directions.
std::optional<std::partial_ordering>
order_call_templates(Parser &parser, const Template &first,
                     const Template &second, size_t arguments,
                     bool reverse = false);
} // namespace cf::front
