#pragma once
#include "front/ast.hpp"

namespace cf::front {
// [class.temporary] A projection selects part of the same complete
// object. Keep the route for a static binding, which has to rebuild
// the glvalue once its owner has permanent storage.
using ProjectionPath = vector<std::pair<Expr, size_t>>;

inline Expr projected_object(Expr e, ProjectionPath *path = nullptr) {
  if (!e)
    return nullptr;
  if ((e->kind == N::Field && e->var && !e->var->type->ref()) ||
      (e->kind == N::MemberAccess && e->text == ".*" && e->type &&
       e->type->k != K::Fn && !e->type->ref()) ||
      e->kind == N::Cast) {
    if (path)
      path->emplace_back(e, 0);
    return e->arg();
  }
  // The parser lowers a[i] to *(a + i) and retains the subscript
  // spelling. An explicit pointer dereference does not extend a lifetime.
  if (e->kind != N::Deref || e->text != "[]")
    return nullptr;
  auto ptr = e->arg();
  if (!ptr || ptr->kind != N::Binary || ptr->text != "+")
    return nullptr;
  for (size_t i = 0; i < ptr->children.size(); ++i) {
    auto op = ptr->arg(i);
    if (!op)
      continue;
    bool decay =
        op->kind == N::Cast || (op->kind == N::Address && op->text == "decay");
    auto array = decay ? op->arg() : op;
    if (!array || !array->type || !array->type->array())
      continue;
    if (path) {
      path->emplace_back(e, 0);
      path->emplace_back(ptr, i);
      if (decay)
        path->emplace_back(op, 0);
    }
    return array;
  }
  return nullptr;
}

// [stmt.return], [class.base.init] A conversion can introduce the
// temporary even if the written expression denotes an existing object.
inline bool binds_to_temporary(Expr e) {
  if (!e)
    return false;
  if (auto source = projected_object(e))
    return binds_to_temporary(source);
  switch (e->kind) {
  case N::Construct:
    return (!e->fn && e->text == "temporary") || !e->lvalue;
  case N::Init:
    return !e->lvalue;
  case N::Call:
  case N::Indirect:
    return !e->lvalue && !e->xvalue;
  case N::Conditional:
    return (e->lvalue || e->xvalue) &&
           (binds_to_temporary(e->arg(1)) || binds_to_temporary(e->arg(2)));
  case N::Binary:
    return e->text == "," && binds_to_temporary(e->arg(1));
  default:
    return false;
  }
}

// Check the initializer actually selected by the constructor. A default
// member initializer can be unused or used in a braced aggregate instead.
inline void check_member_binding(Variable *field, Expr init, const Loc &loc) {
  if (field->type->ref() && binds_to_temporary(init))
    fail(loc,
         "cannot bind reference member '" + field->name +
             "' to a temporary in a constructor",
         "E.ctor.temporary");
}

// [class.temporary], [dcl.init.list] A parenthesized aggregate initializer
// does not propagate lifetime extension into its arguments. Stop before
// traversing subaggregates or the backing array of an initializer_list.
template <class F> void binding_elements(Expr e, const F &visit) {
  if (e->kind == N::Construct && !e->fn && e->text == "temporary") {
    visit(0, false);
    return;
  }
  if (e->kind != N::Init || !e->type || !e->type->aggregate() ||
      e->text == "direct")
    return;
  for (size_t i = 0; i < e->children.size(); ++i) {
    if (!e->arg(i))
      continue;
    if (e->text == "initializer_list") {
      visit(i, false);
      continue;
    }
    auto type = e->type->array() ? e->type->elem
                : e->var         ? e->var->type
                                 : e->type->record->fields.at(i)->type;
    if (type->ref() || type->aggregate())
      visit(i, type->ref());
  }
}

// Only expressions that actually materialize storage can supply an
// extended object. A reference-returning call designates existing storage.
inline bool materialized_binding(Expr e) {
  if (e->kind == N::Init)
    return e->text != "initializer_list" || !e->children.empty();
  if (e->kind == N::Construct)
    return true;
  return (e->kind == N::Call || e->kind == N::Indirect ||
          e->kind == N::Conditional) &&
         !e->lvalue && !e->xvalue && e->type && e->type->indirect_value();
}

// [class.temporary] Follow a binding through projections of its complete
// object and recursively through list-initialized reference elements.
// Visit in completion order. Each conditional arm can own different
// temporaries, but only the evaluated arm will materialize them.
template <class F>
void binding_sources(Expr e, const F &visit, bool bound = true) {
  if (bound)
    while (auto source = projected_object(e))
      e = source;
  if (!e)
    return;
  if (e->kind == N::Conditional) {
    bool glvalue = e->xvalue || e->lvalue;
    if (bound || !glvalue) {
      binding_sources(e->arg(1), visit, glvalue);
      binding_sources(e->arg(2), visit, glvalue);
    }
    if (glvalue)
      return;
  } else if (e->kind == N::Binary && e->text == ",") {
    binding_sources(e->arg(1), visit, bound);
    return;
  } else {
    binding_elements(
        e, [&](size_t i, bool ref) { binding_sources(e->arg(i), visit, ref); });
  }
  // [dcl.init.list] The backing array survives along with its list.
  if (bound || (e->kind == N::Init && e->text == "initializer_list"))
    visit(e);
}
} // namespace cf::front
