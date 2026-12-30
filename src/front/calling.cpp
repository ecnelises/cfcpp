#include "front/calling.hpp"
#include <algorithm>

namespace cf::front {
namespace {
// MS x64 uses a single general-purpose register even for a record
// containing only floating-point members. A nontrivial copy or a deleted
// copy constructor requires caller-owned storage.
ir::Type record_parameter(Ty type) {
  ir::Type bits;
  switch (type->size()) {
  case 1:
    bits = ir::U8;
    break;
  case 2:
    bits = ir::U16;
    break;
  case 4:
    bits = ir::U32;
    break;
  case 8:
    bits = ir::U64;
    break;
  default:
    return ir::Ptr;
  }
  auto copy = transfer_for(type->plain, false, false, false);
  return copy.trivial && !copy.deleted ? bits : ir::Ptr;
}

bool register_result(const Record &r) {
  if (!r.bases.empty() || r.polymorphic() ||
      r.has_provided_constructor_template || !r.destructor.trivial)
    return false;
  for (auto method : r.methods)
    if (!method->defaulted_first() && !method->is_deleted &&
        (method->ctor || method->dtor || transfer_member(*method)))
      return false;
  return std::ranges::all_of(r.fields, [](Variable *v) {
    return v->access == Access::Public && !v->type->ref();
  });
}
} // namespace

bool CallingConvention::microsoft_vbases(const Record &r) const {
  // A construction vfptr in a virtual base still depends on private
  // entries before the vbtable. Never use those with a foreign vbptr.
  return microsoft() && r.has_vbptr() &&
         std::ranges::none_of(r.virtual_bases, [](Variable *base) {
           return base->type->record->polymorphic();
         });
}

std::optional<size_t> CallingConvention::vbase_flag(const Function &f) const {
  if (!f.ctor || !microsoft_vbases(*f.owner))
    return std::nullopt;
  // Fixed-arity constructors append the flag. For an ellipsis it
  // follows 'this' so va_start still follows the last named parameter.
  return f.variadic ? 1 : 1 + f.params.size();
}

void CallingConvention::check_vector_call(Ty signature, const Loc &loc) const {
  // Do not expose ordinary integer or hidden-pointer lowering for a
  // potential homogeneous floating-point aggregate at an ABI boundary.
  if (target.windows_x64() && (signature->elem->indirect_value() ||
                               std::ranges::any_of(signature->params, [](Ty p) {
                                 return p->indirect_value();
                               })))
    fail(loc, "unsupported __vectorcall aggregate signature",
         "E.windows.vectorcall");
}

ir::Type CallingConvention::parameter(Ty type) const {
  if (microsoft() && type->object())
    return record_parameter(type);
  if (microsoft() && type->member_function() && type->size() == 8)
    return ir::U64;
  return type->ir_type();
}

CallResult CallingConvention::result(Ty type, bool member,
                                     bool constructor) const {
  if (microsoft() && constructor)
    return {ir::Ptr};
  if (!type->indirect_value())
    return {type->ir_type()};
  if (microsoft() && type->ms_member) {
    if (type->size() == 8)
      return {ir::U64};
    // PMFs use the first argument register for the result pointer,
    // including on non-static member calls. The object follows in RDX.
    return {ir::Ptr, true};
  }
  if (!microsoft() || !type->object())
    return {ir::Void, true};
  // Non-static members take the result pointer after this, even for a
  // one-byte class. The callee also returns the pointer in RAX.
  if (!member && register_result(*type->record))
    if (auto bits = record_parameter(type); bits != ir::Ptr)
      return {bits};
  return {ir::Ptr, true, member};
}
} // namespace cf::front
