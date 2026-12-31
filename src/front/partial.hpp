#pragma once
#include "front/ast.hpp"
#include <compare>

namespace cf::front {
class Parser;
inline Ty initializer_list_element(Ty target) {
  if (!target->object() ||
      !target->plain->name.starts_with("std::initializer_list<") ||
      target->record->fields.size() != 2)
    return nullptr;
  auto begin = target->record->fields.front()->type;
  auto tail = target->record->fields.back()->type;
  // Recognize both representations used by the target libraries. Check
  // the actual definition, including when an alternate header is selected.
  if (!begin->ptr() || (tail->plain != begin->plain &&
                        !(tail->integral() && tail->ir_type() == ir::U64)))
    return nullptr;
  return begin->elem;
}

// [over.ics.rank] Binding a reference to a cv-qualified version of the
// same type is an exact match. Compare qualifications only between two
// reference bindings, not between a reference and a value parameter.
inline int standard_rank(int rank, Expr argument, Ty parameter) {
  if (!argument->type && argument->kind == N::Init &&
      argument->children.size() == 1)
    argument = argument->arg();
  if (rank == 1 && argument->type && parameter->ref() &&
      argument->type->plain == parameter->elem->plain)
    return 0;
  return rank;
}
// [over.ics.rank] This rule applies in either direction, including
// the final conversion of a conversion function's return value.
inline bool better_real_conversion(Ty common, Ty first, Ty second) {
  if (common->ref())
    common = common->elem;
  if (!common->real())
    return false;
  if (first->ref())
    first = first->elem;
  if (second->ref())
    second = second->elem;
  return first->real() && common->rank() == first->rank() &&
         (second->integral() ||
          (second->real() &&
           (common->rank() != second->rank() ||
            (first->extended_real() && !second->extended_real()))));
}
std::partial_ordering order_qualifiers(bool first_const, bool first_volatile,
                                       bool second_const, bool second_volatile,
                                       bool first_unaligned = false,
                                       bool second_unaligned = false);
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
order_specializations(Parser &parser, const Template &primary,
                      const Template &first, const Template &second);
std::optional<std::partial_ordering>
order_call_templates(Parser &parser, const Template &first,
                     const Template &second, size_t arguments,
                     bool reverse = false, bool address = false);
} // namespace cf::front
