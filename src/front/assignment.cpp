#include "front/assignment.hpp"
#include <algorithm>

namespace cf::front {
namespace {
bool copy_assignment(const Function &fn) {
  if (!fn.method() || fn.function_template ||
      fn.non_object_parameters().size() != 1 ||
      !fn.name.ends_with("::operator="))
    return false;
  auto type = fn.non_object_parameters().front()->type;
  if (type->k == K::Ref)
    type = type->elem;
  return type->plain == fn.owner->type;
}

// [class.copy.assign] An implicitly declared copy assignment takes X& if
// any base or class member has only a non-const copy assignment.
bool const_copy(Ty type) {
  while (type->array())
    type = type->elem;
  if (!type->object())
    return true;
  bool declared = false;
  for (auto fn : type->record->methods) {
    if (!copy_assignment(*fn))
      continue;
    declared = true;
    auto param = fn->non_object_parameters().front()->type;
    if (!param->ref() || param->elem->is_const)
      return true;
  }
  return !declared && std::ranges::all_of(type->record->fields, [](auto field) {
    return const_copy(field->type);
  });
}
} // namespace

AssignmentCandidates::AssignmentCandidates(TypeSystem &types, Ty type,
                                           Overloads declared)
    : candidates(std::move(declared)) {
  type = type->plain;
  auto record = type->record;
  bool suppress_move = false;
  for (auto fn : record->methods) {
    if (copy_assignment(*fn))
      return;
    if (fn->dtor || transfer_member(*fn))
      suppress_move = true;
  }
  copy_source.type = types.ref(types.qualify(type, const_copy(type)));
  copy.owner = record;
  copy.params.push_back(&copy_source);
  candidates.push_back(&copy);
  if (!suppress_move) {
    auto plan = transfer_for(type, true, true, false);
    if (plan.move && !plan.deleted) {
      move_source.type = types.ref(type, true);
      move.owner = record;
      move.params.push_back(&move_source);
      candidates.push_back(&move);
    }
  }
}
} // namespace cf::front
