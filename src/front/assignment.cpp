#include "front/assignment.hpp"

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

// [class.copy.ctor], [class.copy.assign] Determine the signature once,
// when all subobjects are complete. A deleted const copy still counts
// when deriving the parameter type of a containing class.
bool accepts_const(const Record &record, bool assignment) {
  bool declared = false;
  for (auto fn : record.methods) {
    if (assignment ? !copy_assignment(*fn)
                   : (!fn->ctor || !transfer_member(*fn)))
      continue;
    auto param = fn->non_object_parameters().front()->type;
    if (param->k == K::RRef)
      continue;
    declared = true;
    if (!param->ref() || param->elem->is_const)
      return true;
  }
  if (declared)
    return false;
  for (auto field : record.fields) {
    if (field->is_virtual_base && (!assignment && record.abstract))
      continue;
    auto type = field->type;
    while (type->array())
      type = type->elem;
    if (type->object() && !type->record->accepts_const_copy(assignment))
      return false;
  }
  return true;
}
} // namespace

void complete_copy_parameters(Record &r) {
  r.const_copy = accepts_const(r, false);
  r.const_assignment = accepts_const(r, true);
}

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
  copy_source.type = types.ref(types.qualify(type, record->const_assignment));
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
