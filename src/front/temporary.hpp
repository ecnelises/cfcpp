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

// Direct list initialization of an aggregate extends its reference
// elements. Parenthesized reference elements expire at the end of the
// full-expression. Only descend into the aggregate's own subobjects.
template <class F> void binding_elements(Expr e, const F &visit) {
  if (e->kind == N::Construct && !e->fn && e->text == "temporary") {
    visit(0, false);
    return;
  }
  if (e->kind != N::Init || !e->type || !e->type->aggregate())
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
    if (type->ref() ? e->text != "direct" : type->aggregate())
      visit(i, type->ref());
  }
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
