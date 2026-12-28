#pragma once
#include "front/ast.hpp"

namespace cf::front {
struct Lower;
Ty allocation_alignment(TypeSystem &types);
void declare_storage(Context &ctx);

// The count is stored at the allocation address. Account for the
// alignment of the first element even when the cookie itself is smaller.
// Microsoft x64 counts leaf elements of a multidimensional array. Other
// native profiles retain their outer count and 16-byte minimum prefix.
struct ArrayCookie {
  int bytes;
  Ty element;
  ArrayCookie(const Target &target, Ty type)
      : bytes(type->align()), element(type) {
    bool microsoft = target.windows_x64() && target.abi == Target::MSVC;
    int minimum = microsoft ? 8 : 16;
    if (bytes < minimum)
      bytes = minimum;
    if (microsoft)
      while (element->array())
        element = element->elem;
  }
  struct Bounds {
    int storage, count, size;
  };
  Bounds read(Lower &code, int first) const;
};

inline bool is_storage_operator(string_view id) {
  return id == "operator new" || id == "operator new[]" ||
         id == "operator delete" || id == "operator delete[]";
}
inline bool replaceable_allocation(const Function &op) {
  if (op.owner || op.function_template || op.variadic)
    return false;
  auto n = op.params.size();
  if (n > 1 && op.params[n - 1]->type->k == K::Ref) {
    auto t = op.params[n - 1]->type->elem;
    if (t->is_const && !t->is_volatile && t->plain->name == "std::nothrow_t")
      --n;
  }
  return n == 1 ||
         (n == 2 && op.params[1]->type->plain->name == "std::align_val_t");
}
// [basic.stc.dynamic.deallocation] Parameter order is part of the
// classification, including for a destroying operator delete.
struct DeleteForm {
  bool usual = false;
  bool destroying = false;
  bool sized = false;
  bool aligned = false;
};
inline bool alignment_type(Ty t) {
  return t->plain->name == "std::align_val_t";
}
inline bool placement_function(const Function &op) {
  return op.variadic || op.params.size() > 2 ||
         (op.params.size() == 2 && !alignment_type(op.params[1]->type));
}
inline bool non_allocating(const Function &op, TypeSystem &ty) {
  return !op.owner && op.params.size() == 2 && !op.variadic &&
         op.params[1]->type->plain == ty.ptr(ty[K::Void]);
}
inline DeleteForm delete_form(const Function *op, const TypeSystem &ty) {
  DeleteForm form;
  if (!op || op->variadic || op->params.empty() || op->function_template)
    return form;
  auto params = std::span(op->params).subspan(1);
  if (!params.empty() &&
      params[0]->type->plain->name == "std::destroying_delete_t") {
    form.destroying = true;
    params = params.subspan(1);
  }
  if (!params.empty() && params[0]->type->plain == ty.size_type()) {
    form.sized = true;
    params = params.subspan(1);
  }
  if (!params.empty() && alignment_type(params[0]->type)) {
    form.aligned = true;
    params = params.subspan(1);
  }
  form.usual = params.empty();
  return form;
}
} // namespace cf::front
