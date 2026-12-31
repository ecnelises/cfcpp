#include "front/calling.hpp"
#include <algorithm>

namespace cf::front {
namespace {
// Both Windows x64 profiles use a general-purpose register for a
// register-sized aggregate, including one with floating-point members.
// The C++ ABI determines which classes may use this representation.
ir::Type record_parameter(Ty type, bool mingw = false) {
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
  if (mingw)
    return trivial_for_calls(type) ? bits : ir::Ptr;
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

// MSVC assigns SIMD registers to the intrinsic types declared by the
// Windows headers. Neither the attribute on an arbitrary user type nor
// a matching spelling on its own changes the calling convention. __m64
// uses ordinary integer passing. Check the layout before moving a lane.
int simd_width(Ty type) {
  if (!type->object() || !type->record->intrin_type)
    return 0;
  auto name = unqualified(type->record->name);
  if (name.ends_with("i") || name.ends_with("d"))
    name.pop_back();
  int width = name == "__m128"   ? 16
              : name == "__m256" ? 32
              : name == "__m512" ? 64
                                 : 0;
  return type->size() == width ? width : 0;
}

// Flatten contiguous fields, direct bases and array elements. Union
// alternatives overlap, so count only the largest alternative. Check the
// actual layout at every level to exclude padding and mixed element types.
Ty homogeneous_element(Ty type) {
  if (type->real() && type->size() == ir::size(type->ir_type()))
    return type->plain;
  if (simd_width(type))
    return type->plain;
  if (type->size() > 4 * 64)
    return nullptr;
  if (type->array())
    return type->count ? homogeneous_element(type->elem) : nullptr;
  if (!type->object())
    return nullptr;
  auto &record = *type->record;
  if (record.polymorphic() || !record.virtual_bases.empty() ||
      !record.padding.empty())
    return nullptr;
  Ty element = nullptr;
  int bytes = 0;
  auto append = [&](Variable *field) {
    if (field->is_bit_field() || field->offset != (record.is_union ? 0 : bytes))
      return false;
    Ty part = homogeneous_element(field->type);
    // SIMD fields of the same register width are homogeneous even
    // when their individual elements have different scalar types.
    if (!part ||
        (element && element != part &&
         (!simd_width(part) || simd_width(part) != simd_width(element))))
      return false;
    element = part;
    int extent = field->type->size();
    bytes = record.is_union ? std::max(bytes, extent) : bytes + extent;
    return true;
  };
  // fields already starts with the direct base subobjects.
  if (!std::ranges::all_of(record.fields, append) || bytes != type->size())
    return nullptr;
  return element;
}

Ty hva_element(Ty type) {
  if (!type->object())
    return nullptr;
  auto element = homogeneous_element(type);
  if (!element || type->size() > 4 * element->size())
    return nullptr;
  auto copy = transfer_for(type->plain, false, false, false);
  return copy.trivial && !copy.deleted ? element : nullptr;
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

ir::VectorCall CallingConvention::convention(Ty signature, bool member) const {
  if (!vector_abi()) {
    if (!member && target.windows_x64())
      if (int width = simd_width(signature->elem))
        return ir::VectorCall({{0, ir::Void, 1, true, width}}, false);
    return {};
  }
  vector<ir::HVA> shapes;
  auto add = [&](Ty type, int index, bool output) {
    if (auto element = hva_element(type)) {
      int width = simd_width(element);
      shapes.push_back({index, width ? ir::Void : element->ir_type(),
                        type->size() / element->size(), output, width,
                        !output && width && type->plain == element});
    }
  };
  add(signature->elem, 0, true);
  int index = int(member) + int(result(signature->elem, member, false).hidden);
  for (auto type : signature->params)
    add(type, index++, false);
  return ir::VectorCall(std::move(shapes));
}

ir::Type CallingConvention::parameter(Ty type) const {
  if (vector_abi() && hva_element(type))
    return ir::Ptr;
  if (target.windows_x64() && type->object())
    return record_parameter(type, !microsoft() && !vector_abi());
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
  // Use a CFIR destination even for a register result. It is internal
  // to the caller and callee and consumes no physical argument slot.
  // The Microsoft C++ ABI retains the result buffer after the receiver
  // on non-static methods even for an intrinsic SIMD result.
  if ((vector_abi() && hva_element(type)) ||
      (!member && target.windows_x64() && simd_width(type)))
    return {ir::Ptr, true};
  if (microsoft() && type->ms_member) {
    if (type->size() == 8)
      return {ir::U64};
    // PMFs use the first argument register for the result pointer,
    // including on non-static member calls. The object follows in RDX.
    return {ir::Ptr, true};
  }
  if (target.windows_x64() && !microsoft() && !vector_abi()) {
    // MinGW uses the same small-record return rule for methods and free
    // functions. A hidden result pointer precedes this and returns in RAX.
    if (type->object())
      if (auto bits = record_parameter(type, true); bits != ir::Ptr)
        return {bits};
    return {ir::Ptr, true};
  }
  if ((!microsoft() && !vector_abi()) || !type->object())
    return {ir::Void, true};
  // Non-static members take the result pointer after this, even for a
  // one-byte class. The callee also returns the pointer in RAX.
  if (!member && register_result(*type->record))
    if (auto bits = record_parameter(type); bits != ir::Ptr)
      return {bits};
  return {ir::Ptr, true, member};
}
} // namespace cf::front
