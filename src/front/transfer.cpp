#include "front/calling.hpp"
#include "front/layout.hpp"
#include "front/lower.hpp"
#include "front/partial.hpp"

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
  return param->ref() ? param->elem->plain == f.owner->type
                      : !f.ctor && param->plain == f.owner->type;
}

namespace {
// A subobject assignment always has an lvalue receiver, including in a
// move assignment. Only the source may be an xvalue. Compare the two
// bindings independently just as for an explicit call to operator=.
struct Receiver {
  bool reference = true;
  bool is_const = false;
  bool is_volatile = false;
  explicit Receiver(const Function &fn)
      : is_const(fn.is_const), is_volatile(fn.is_volatile) {
    if (fn.explicit_object()) {
      Ty param = fn.params.front()->type;
      reference = param->ref();
      if (reference) {
        is_const = param->elem->is_const;
        is_volatile = param->elem->is_volatile;
      }
    }
  }
};

bool binds_source(Ty param, bool rvalue, bool is_const, bool is_volatile) {
  if (!param->ref())
    return true;
  if ((is_const && !param->elem->is_const) ||
      (is_volatile && !param->elem->is_volatile))
    return false;
  if (param->k == K::RRef)
    return rvalue;
  return !rvalue || (param->elem->is_const && !param->elem->is_volatile);
}

bool accepts_receiver(const Function &method, Ty type) {
  if (method.explicit_object()) {
    Ty param = method.params.front()->type;
    return binds_source(param, false, type->is_const, type->is_volatile);
  }
  Node object{N::Empty, {}, type};
  object.lvalue = true;
  return method.accepts_implicit_object(&object);
}

bool better_transfer(const Function &a, const Function &b) {
  auto first = a.non_object_parameters().front()->type;
  auto second = b.non_object_parameters().front()->type;
  auto arg = order_references(first, second);
  if (arg < 0)
    return false;
  if (!a.ctor) {
    Receiver left(a), right(b);
    if (left.reference && right.reference) {
      auto object = order_qualifiers(left.is_const, left.is_volatile,
                                     right.is_const, right.is_volatile);
      if (object != 0)
        return object > 0;
    }
  }
  // Only the first parameter consumes a supplied argument. Trailing
  // defaults cannot make an otherwise identical binding better.
  if (arg > 0)
    return true;
  if (first == second) {
    if (a.constrained != b.constrained)
      return a.constrained;
    if (a.constrained && a.owner) {
      for (auto &[more, less] : a.owner->subsumed_transfers)
        if (more == &a && less == &b)
          return true;
    }
  }
  return false;
}

struct TransferCandidates {
  Function *first = nullptr;
  Overloads others;

  void add(Function *method) {
    if (!first)
      first = method;
    else
      others.push_back(method);
  }

  Function *best() const {
    auto winner = first;
    for (auto method : others)
      if (better_transfer(*method, *winner))
        winner = method;
    if (winner != first && !better_transfer(*winner, *first))
      return nullptr;
    for (auto method : others)
      if (winner != method && !better_transfer(*winner, *method))
        return nullptr;
    return winner;
  }
};

Transfer select_transfer(Ty type, bool assignment, bool rvalue,
                         bool const_source, bool definition,
                         bool implicit = false,
                         Function *declaration = nullptr) {
  Transfer result;
  result.move = rvalue && !const_source;
  result.const_source = const_source;
  if (assignment && (type->ref() || (type->is_const && !type->object())))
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
  TransferCandidates candidates;
  bool suppress_move = false, declares_move = false, declares_copy = false;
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
    declares_copy |= !takes_rvalue;
    if (!method->constraint_satisfied.value_or(true) || definition ||
        (implicit && method->explicit_ctor))
      continue;
    if (takes_rvalue && method->is_deleted && method->defaulted_first())
      continue;
    if (assignment && !accepts_receiver(*method, type))
      continue;
    if (binds_source(param, rvalue, const_source, type->is_volatile))
      candidates.add(method);
  }
  auto selected = definition ? declaration : candidates.best();
  if (candidates.first && !selected) {
    result.ambiguous = true;
    result.deleted = true;
    return result;
  }
  if (selected) {
    result.selected = selected;
    auto param = selected->non_object_parameters().front()->type;
    result.move = param->k == K::RRef;
    result.argument_rvalue = rvalue;
    result.deleted |= selected->is_deleted;
    if (!selected->defaulted) {
      result.method = selected;
      result.trivial = false;
      result.no_throw = selected->no_throw;
      if (result.no_throw && result.needs_arguments())
        for (auto p : selected->non_object_parameters().subspan(1))
          result.no_throw &= !default_argument_throws(p->init);
      // [class.copy.assign] The enclosing definition initializes and
      // destroys any parameter object and discards the result. A failed
      // initialization does not change the overload set.
      if (result.by_value()) {
        auto argument = implicit_transfer(type->plain, rvalue, const_source);
        result.no_throw &= argument.no_throw && destruction_of(type).no_throw;
      }
      if (!selected->ctor && selected->result->object())
        result.no_throw &= destruction_of(selected->result).no_throw;
      return result;
    }
    result.const_source = param->elem->is_const;
  } else {
    result.move &= !suppress_move;
    result.deleted |= assignment && (type->is_const || type->is_volatile);
    if (!result.move) {
      // An implicit copy has a single signature for the class, including
      // when a mutable argument binds to its const reference.
      result.const_source = record->accepts_const_copy(assignment);
      result.no_match =
          declares_copy || ((const_source || rvalue) && !result.const_source);
      result.deleted |= result.no_match || declares_move;
    }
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

Transfer declared_transfer(Function &declaration) {
  auto param = declaration.non_object_parameters().front()->type;
  return select_transfer(declaration.owner->type, !declaration.ctor,
                         param->k == K::RRef, param->elem->is_const, true,
                         false, &declaration);
}

Transfer implicit_transfer(Ty type, bool rvalue, bool const_source) {
  auto plan = transfer_for(type, false, rvalue, const_source);
  if (!plan.ambiguous && (!plan.selected || !plan.selected->explicit_ctor))
    return plan;
  // [over.match.ctor] Copy-initialization excludes explicit constructors,
  // including those tied with a non-explicit copy for the same reference.
  auto copy = select_transfer(type, false, rvalue, const_source, false, true);
  copy.bind_copy = !copy.ambiguous;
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
    if (e->text == "array binding")
      return transfers(e->type->elem, e->arg(1));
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
  bool definition = source && source->defaulted && use == source->body &&
                    source->owner && source->owner->type == type->plain;
  auto plan = definition ? declared_transfer(*source)
                         : transfer_for(type, assignment, rvalue, const_source);
  if (plan.deleted) {
    string msg = assignment ? "use of deleted assignment operator"
                            : "use of deleted copy or move constructor";
    if (plan.selected && !plan.selected->deletion_message.empty())
      msg += ": " + plan.selected->deletion_message;
    fail(b.loc, std::move(msg),
         assignment ? "E.assign.deleted" : "E.copy.deleted");
  }
  auto method = plan.method;
  if (!method && plan.selected &&
      (plan.selected->defaulted_late || plan.selected->contracts) &&
      plan.selected != source)
    method = plan.selected;
  if (plan.needs_arguments() || plan.needs_assignment_call()) {
    auto it = ctx.transfer_calls.find(use);
    if (it != ctx.transfer_calls.end())
      for (auto &prepared : it->second)
        if (prepared.matches(plan)) {
          bound[prepared.source] = src;
          if (prepared.target) {
            bound[prepared.target] = dest;
            discard(prepared.expression);
            bound.erase(prepared.target);
          } else
            call(prepared.expression, dest, nullptr, as_base);
          bound.erase(prepared.source);
          return;
        }
    fail(b.loc, "missing arguments for memberwise transfer",
         "E.copy.arguments");
  }
  if (method) {
    vector<int> args{dest, src};
    auto name =
        assignment ? method->symbol : constructor_entry(*method, as_base, args);
    CallingConvention abi{module.target, method->vector_call};
    auto result = abi.result(*method);
    external(name, result.type, std::move(args));
    if (method->vector_call)
      out.code.back().vector_call = abi.convention(*method, ctx.types);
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
    int bytes = type->ref() ? ir::size(ir::Ptr) : type->size();
    if ((assignment || as_base) && type->object())
      bytes = type->record->base_size();
    b.emit(ir::Copy, ir::Void, {dest, src}, bytes);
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
      auto address = [&](int p) {
        return field->is_virtual_base
                   ? subobject_address(p, type->record, field->offset,
                                       field->type->record)
                   : field_address(p, field);
      };
      int target = address(dest);
      int source = address(src);
      member(target, source, field->type, field->is_base,
             plan.const_subobject(field, field->type));
    }
    if (!assignment)
      set_dynamic_type(dest, type->record);
  }
  rollback.resize(start);
}
} // namespace cf::front
