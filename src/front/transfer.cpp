#include "front/lower.hpp"

namespace cf::front {
bool transfer_member(const Function &f) {
  if (!f.owner || f.function_template || f.params.size() != 1 ||
      (!f.ctor && !f.name.ends_with("::operator=")))
    return false;
  auto param = f.params.front()->type;
  return param->ref() && param->elem->plain == f.owner->type;
}

Transfer transfer_for(Ty type, bool assignment, bool rvalue,
                      bool const_source) {
  Transfer result;
  result.move = rvalue && !const_source;
  result.const_source = const_source;
  if (assignment && (type->is_const || type->ref()))
    result.deleted = true;
  if (type->array()) {
    auto element = transfer_for(type->elem, assignment, rvalue, const_source);
    // Arrays have no operation of their own. The element function must be
    // invoked once for each subobject, even when the first address coincides.
    element.method = nullptr;
    element.selected = nullptr;
    return element;
  }
  if (!type->object()) {
    if (type->k == K::RRef && !result.move)
      result.deleted = true;
    return result;
  }

  auto record = type->record;
  Function *copy = nullptr, *move = nullptr;
  bool suppress_move = false, declares_move = false;
  for (auto method : record->methods) {
    if (method->dtor)
      suppress_move = true;
    if (!transfer_member(*method))
      continue;
    suppress_move = true;
    auto param = method->params.front()->type;
    bool takes_rvalue = param->k == K::RRef;
    declares_move |= takes_rvalue;
    if (method->ctor == assignment)
      continue;
    auto &slot = takes_rvalue ? move : copy;
    if (!slot || param->elem->is_const == const_source)
      slot = method;
  }
  if (!move && suppress_move)
    result.move = false;
  auto selected = result.move ? move : copy;
  if (selected) {
    result.selected = selected;
    auto param = selected->params.front()->type;
    if (selected->is_deleted ||
        ((const_source || (rvalue && !result.move)) && !param->elem->is_const))
      result.deleted = true;
    result.const_source = param->elem->is_const;
    if (!selected->defaulted) {
      result.method = selected;
      result.trivial = false;
      result.no_throw = selected->no_throw;
      return result;
    }
  } else if (!result.move) {
    result.deleted |= declares_move;
  }
  result.trivial = !record->polymorphic();
  for (auto field : record->fields) {
    auto sub = transfer_for(field->type, assignment, result.move,
                            result.const_source || field->type->is_const);
    result.deleted |= sub.deleted || (record->is_union && !sub.trivial);
    if (sub.selected && !sub.selected->owner->permits(
                            sub.selected->access, record, selected,
                            field->is_base ? record : sub.selected->owner))
      result.deleted = true;
    result.no_throw &= sub.no_throw;
    result.trivial &= sub.trivial;
  }
  if (selected && selected->explicit_noexcept)
    result.no_throw = selected->no_throw;
  // An implicitly generated move whose definition would be deleted is
  // ignored by overload resolution. A const copy may still be viable.
  if (result.move && result.deleted && !selected)
    return transfer_for(type, assignment, false, true);
  return result;
}

Transfer implicit_transfer(Ty type, bool rvalue, bool const_source) {
  auto plan = transfer_for(type, false, rvalue, const_source);
  if (!plan.selected || !plan.selected->explicit_ctor)
    return plan;
  // [over.match.ctor] Copy-initialization excludes explicit constructors.
  // A viable non-explicit const copy may still bind an xvalue (or a
  // non-const lvalue for which the preferred copy was explicit).
  auto copy = transfer_for(type, false, false, true);
  if (copy.selected && copy.selected->explicit_ctor)
    copy.deleted = true;
  copy.bind_copy = true;
  return copy;
}

void Lower::transfer(int dest, int src, Ty type, bool assignment, bool rvalue,
                     bool const_source) {
  auto plan = transfer_for(type, assignment, rvalue, const_source);
  if (plan.deleted)
    fail(b.loc,
         assignment ? "use of deleted assignment operator"
                    : "use of deleted copy or move constructor",
         assignment ? "E.assign.deleted" : "E.copy.deleted");
  if (plan.method) {
    external(plan.method->symbol, plan.method->result->ir_type(), {dest, src});
    if (ctx.exceptions && !plan.no_throw && plan.method->can_propagate)
      check_exception();
    return;
  }
  if (plan.trivial || (type->object() && type->record->is_union)) {
    b.emit(ir::Copy, ir::Void, {dest, src}, type->size());
    return;
  }
  // An exception from one member destroys the preceding members only.
  size_t start = rollback.size();
  auto member = [&](int delta, Ty part) {
    auto field = offset(dest, delta);
    transfer(field, offset(src, delta), part, assignment, plan.move,
             plan.const_source || part->is_const);
    if (!assignment)
      completed_part(field, part);
  };
  if (type->array()) {
    for (int i = 0; i < type->count; ++i)
      member(i * type->elem->size(), type->elem);
  } else {
    for (auto field : type->record->fields)
      member(field->offset, field->type);
    if (!assignment)
      set_dynamic_type(dest, type->record);
  }
  rollback.resize(start);
}
} // namespace cf::front
