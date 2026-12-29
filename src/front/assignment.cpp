#include "front/assignment.hpp"
#include <algorithm>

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
// [namespace.udecl] The assignment implicitly declared in the derived
// class hides a matching base declaration. Compare the source parameter,
// without discarding other overloads introduced by the same using.
void hide_matching_assignment(Overloads &set, Record *record, Ty source) {
  std::erase_if(set, [&](Function *fn) {
    return fn->owner != record && fn->implicit_object() &&
           !fn->function_template && !fn->is_const && !fn->is_volatile &&
           !fn->variadic && fn->params.size() == 1 &&
           fn->params.front()->type == source;
  });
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
  if (assignment)
    hide_matching_assignment(candidates, record, copy_source.type);
  candidates.push_back(&copy);
  if (!suppress_move) {
    auto plan = transfer_for(type, assignment, true, false);
    if (plan.move && !plan.deleted) {
      move_source.type = types.ref(type, true);
      move.owner = record;
      move.ctor = !assignment;
      move.params.push_back(&move_source);
      if (assignment)
        hide_matching_assignment(candidates, record, move_source.type);
      candidates.push_back(&move);
    }
  }
}

void Context::include_assignments(Record *record, Overloads &set) {
  if (!record->complete)
    return;
  auto [it, fresh] = assignment_members.try_emplace(record);
  if (fresh) {
    auto t = record->type;
    SpecialMemberCandidates implicit(types, t, SpecialOperation::Assign, {});
    for (auto candidate : implicit.all()) {
      auto source = candidate->params.front()->type;
      auto plan = declared_transfer(t, true, source->k == K::RRef,
                                    source->elem->is_const);
      auto &fn = functions.emplace_back();
      fn.name = record->name + "::operator=";
      fn.loc = record->loc;
      fn.owner = record;
      fn.result = types.ref(t);
      fn.self = variable("this", types.ptr(t), fn.loc, Storage::Parameter);
      fn.params.push_back(variable("", source, fn.loc, Storage::Parameter));
      fn.is_deleted = plan.deleted;
      fn.defined = fn.constant = !plan.deleted;
      fn.no_throw = plan.no_throw;
      fn.weak = fn.inline_decl = fn.defaulted = true;
      fn.symbol = mangle(fn);
      // A Microsoft class import includes the compiler-generated entries.
      // Keep the definition available for constant evaluation only.
      if (!fn.is_deleted && record->dll == DllStorage::Import &&
          opt.target.abi == Target::MSVC)
        dll_linkage(fn.symbol, record->dll, fn.loc, false, false);
      it->second.push_back(&fn);
    }
  }
  for (auto fn : it->second) {
    hide_matching_assignment(set, record, fn->params.front()->type);
    set.push_back(fn);
  }
}
} // namespace cf::front
