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
} // namespace cf::front
