#include "front/layout.hpp"
#include "front/lower.hpp"

namespace cf::front {
bool transfer_member(const Function &f) {
  auto params = f.non_object_parameters();
  if (!f.owner || f.function_template || params.empty() ||
      (!f.ctor && (params.size() != 1 || !f.name.ends_with("::operator="))))
    return false;
  // [class.copy.ctor] Every parameter after the first must have a
  // default. A deferred default counts without instantiating it.
  for (auto p : params.subspan(1))
    if (!p->has_initializer())
      return false;
  auto param = params.front()->type;
  return param->ref() && param->elem->plain == f.owner->type;
}

namespace {
Transfer select_transfer(Ty type, bool assignment, bool rvalue,
                         bool const_source, bool definition) {
  Transfer result;
  result.move = rvalue && !const_source;
  result.const_source = const_source;
  if (assignment && (type->is_const || type->ref()))
    result.deleted = true;
  if (type->array()) {
    auto element = transfer_for(type->elem, assignment, rvalue, const_source);
    // Only the element selects a function. Preserve the original source
    // category for each element in the lowering loop.
    element.method = nullptr;
    element.selected = nullptr;
    element.move = rvalue;
    element.const_source = const_source;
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
    auto param = method->non_object_parameters().front()->type;
    bool takes_rvalue = param->k == K::RRef;
    declares_move |= takes_rvalue;
    if (method->ctor == assignment)
      continue;
    auto &slot = takes_rvalue ? move : copy;
    // An rvalue falling back to copy cannot bind a non-const lvalue
    // reference even when the source itself is non-const.
    bool want_const = const_source || (rvalue && !takes_rvalue);
    if (!slot || param->elem->is_const == want_const)
      slot = method;
  }
  if (rvalue && move)
    result.move = !const_source ||
                  move->non_object_parameters().front()->type->elem->is_const;
  if (!move && suppress_move)
    result.move = false;
  auto selected = result.move ? move : copy;
  if (selected) {
    result.selected = selected;
    auto param = selected->non_object_parameters().front()->type;
    if (selected->is_deleted ||
        ((const_source || (rvalue && !result.move)) && !param->elem->is_const))
      result.deleted = true;
    result.const_source = param->elem->is_const;
    if (!selected->defaulted) {
      result.method = selected;
      result.trivial = false;
      result.no_throw = selected->no_throw;
      if (result.no_throw && result.needs_arguments())
        for (auto p : selected->non_object_parameters().subspan(1))
          result.no_throw &= !default_argument_throws(p->init);
      return result;
    }
  } else if (!result.move) {
    // The implicit parameter has one signature for the class. Even a
    // mutable argument can bind to const X& and copy const subobjects.
    result.const_source = record->accepts_const_copy(assignment);
    result.deleted |=
        declares_move || ((const_source || rvalue) && !result.const_source);
  }
  result.trivial = record->virtual_bases.empty() && !record->polymorphic();
  for (auto field : record->fields) {
    if (!assignment && record->abstract && field->is_virtual_base)
      continue;
    // [class.copy.ctor], [class.copy.assign] Inspect the selected
    // element function even when the member is an array of class type.
    Ty part = field->type;
    while (part->array())
      part = part->elem;
    auto sub = transfer_for(part, assignment, result.move,
                            result.const_subobject(field, part));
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
  if (selected && (selected->defaulted_late || selected->contracts)) {
    // Out-of-class defaulting preserves the declared exception
    // specification and a non-trivial callable entry point.
    result.trivial = false;
    result.no_throw = selected->no_throw;
  }
  // A defaulted move defined as deleted is ignored at a call. Keep
  // the deleted declaration for class completion and reflection.
  if (!definition && result.move && result.deleted &&
      (!selected || selected->defaulted_first()))
    return transfer_for(type, assignment, false, true);
  return result;
}
} // namespace

Transfer transfer_for(Ty type, bool assignment, bool rvalue,
                      bool const_source) {
  return select_transfer(type, assignment, rvalue, const_source, false);
}

Transfer declared_transfer(Ty type, bool assignment, bool move, bool is_const) {
  return select_transfer(type, assignment, move, is_const, true);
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

// A glvalue can initialize a by-value parameter, a subobject, a result
// object or a temporary without an explicit constructor call in the HIR.
// noexcept and the propagation pass must see the same implicit operations
// as Lower::init, even when the selected function itself cannot throw.
bool implicit_operation_throws(Expr e, Ty result) {
  auto transfers = [](Ty type, Expr arg) {
    return type && type->object() && arg && (arg->lvalue || arg->xvalue) &&
           !transfer_for(type, false, arg->xvalue, arg->type->is_const)
                .no_throw;
  };
  if (e->children.empty())
    return false;
  switch (e->kind) {
  case N::Decl:
    return transfers(e->var->type, e->arg());
  case N::Return:
    return transfers(result, e->arg());
  case N::Conditional:
    return !e->lvalue && !e->xvalue &&
           (transfers(e->type, e->arg(1)) || transfers(e->type, e->arg(2)));
  case N::Assign:
    return e->type->object() && !transfer_for(e->type, true, !e->arg(1)->lvalue,
                                              e->arg(1)->type->is_const)
                                     .no_throw;
  case N::Construct:
    if (e->text == "inherited")
      return false; // The original base call is a separate child.
    if (!e->fn)
      return transfers(e->type, e->arg());
    [[fallthrough]];
  case N::Indirect:
  case N::Call: {
    size_t first = !e->fn || (e->fn->implicit_object() && !e->fn->ctor);
    Ty indirect = nullptr;
    if (!e->fn)
      indirect =
          e->arg()->type->k == K::Fn ? e->arg()->type : e->arg()->type->elem;
    auto count = indirect ? indirect->params.size() : e->fn->params.size();
    for (size_t i = 0; i < count && first + i < e->children.size(); ++i) {
      auto type = indirect ? indirect->params[i] : e->fn->params[i]->type;
      if (type->object() && (transfers(type, e->arg(first + i)) ||
                             !destruction_of(type).no_throw))
        return true;
    }
    return false;
  }
  case N::Init:
    if (!e->type || !e->type->aggregate())
      return false;
    for (size_t i = 0; i < e->children.size(); ++i) {
      auto type = e->type->array() ? e->type->elem
                  : e->text == "initializer_list"
                      ? e->type->record->fields.front()->type->elem
                  : e->var ? e->var->type
                           : e->type->record->fields.at(i)->type;
      if (transfers(type, e->arg(i)))
        return true;
    }
    return false;
  default:
    return false;
  }
}

void Lower::transfer(int dest, int src, Ty type, bool assignment, bool rvalue,
                     bool const_source, bool as_base, Expr use) {
  auto plan = transfer_for(type, assignment, rvalue, const_source);
  if (plan.deleted)
    fail(b.loc,
         assignment ? "use of deleted assignment operator"
                    : "use of deleted copy or move constructor",
         assignment ? "E.assign.deleted" : "E.copy.deleted");
  auto method = plan.method;
  if (!method && plan.selected &&
      (plan.selected->defaulted_late || plan.selected->contracts) &&
      plan.selected != source)
    method = plan.selected;
  if (plan.needs_arguments()) {
    auto it = ctx.transfer_calls.find(use);
    if (it != ctx.transfer_calls.end())
      for (auto prepared : it->second)
        if (prepared->fn == method) {
          bound[prepared->arg()] = src;
          call(prepared, dest, nullptr, as_base);
          bound.erase(prepared->arg());
          return;
        }
    fail(b.loc, "missing copy constructor arguments", "E.copy.arguments");
  }
  if (method) {
    auto name = method->symbol;
    if (!assignment && as_base && !type->record->virtual_bases.empty())
      name += ".base";
    external(name, method->result->ir_type(), {dest, src});
    if (ctx.exceptions && !plan.no_throw && method->can_propagate)
      check_exception();
    return;
  }
  // An empty base can share its address with a nonempty subobject.
  // A trivial assignment through an empty base reference writes no bytes.
  if (plan.trivial && empty_class(type))
    return;
  if (plan.trivial || (type->object() && type->record->is_union)) {
    // A reference member stores a binding. sizeof(T&) describes the
    // referent and may be smaller or larger than the stored pointer.
    b.emit(ir::Copy, ir::Void, {dest, src},
           type->ref() ? ir::size(ir::Ptr) : type->size());
    return;
  }
  // An exception from one member destroys the preceding members only.
  size_t start = rollback.size();
  auto member = [&](int target, int source, Ty part, bool base,
                    bool immutable) {
    auto keep = temps.size();
    transfer(target, source, part, assignment, plan.move, immutable, base, use);
    if (!assignment)
      completed_part(target, part, base);
    // [class.temporary] Default-argument temporaries in an array copy
    // are destroyed before the next element is initialized.
    finish_temps(keep);
  };
  if (type->array()) {
    for (int i = 0; i < type->count; ++i) {
      int delta = i * type->elem->size();
      // Both offsets emit instructions. Sequence them like the class
      // case below so the host's argument order cannot change CFIR.
      int target = offset(dest, delta);
      int source = offset(src, delta);
      member(target, source, type->elem, false,
             plan.const_source || type->elem->is_const);
    }
  } else {
    if (!assignment && !as_base)
      link_bases(dest, type->record);
    for (auto field : type->record->fields) {
      if (as_base && field->is_virtual_base)
        continue;
      int target = subobject_address(dest, type->record, field->offset);
      int source = subobject_address(src, type->record, field->offset);
      member(target, source, field->type, field->is_base,
             plan.const_subobject(field, field->type));
    }
    if (!assignment)
      set_dynamic_type(dest, type->record);
  }
  rollback.resize(start);
}
} // namespace cf::front
