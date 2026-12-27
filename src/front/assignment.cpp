#include "front/assignment.hpp"

namespace cf::front {
namespace {
bool copy_assignment(const Function &fn) {
  return !fn.ctor && transfer_member(fn) &&
         fn.non_object_parameters().front()->type->k != K::RRef;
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

SpecialMemberCandidates::SpecialMemberCandidates(TypeSystem &types, Ty type,
                                                 SpecialOperation operation,
                                                 Overloads declared)
    : candidates(std::move(declared)) {
  type = type->plain;
  auto record = type->record;
  bool assignment = operation == SpecialOperation::Assign;
  bool suppress_move = false;
  for (auto fn : record->methods) {
    if (fn->dtor)
      suppress_move = true;
    if (transfer_member(*fn)) {
      if (fn->ctor != assignment &&
          fn->non_object_parameters().front()->type->k != K::RRef)
        return;
      suppress_move = true;
    }
  }
  copy_source.type =
      types.ref(types.qualify(type, record->accepts_const_copy(assignment)));
  copy.owner = record;
  copy.ctor = !assignment;
  copy.params.push_back(&copy_source);
  candidates.push_back(&copy);
  if (!suppress_move) {
    auto plan = transfer_for(type, assignment, true, false);
    if (plan.move && !plan.deleted) {
      move_source.type = types.ref(type, true);
      move.owner = record;
      move.ctor = !assignment;
      move.params.push_back(&move_source);
      candidates.push_back(&move);
    }
  }
}
} // namespace cf::front
