#pragma once
#include "front/ast.hpp"

namespace cf::front {
// Itanium C++ ABI eligibility for the underlying C calling convention.
// Copy and move assignment operators do not participate.
bool trivial_for_calls(Ty record);

// The expression representation of a class prvalue is its address.
// The type at a call boundary can instead be an integer of the same size.
struct CallResult {
  ir::Type type;
  bool hidden = false;
  bool after_this = false;
};
struct CallingConvention {
  Target target;
  bool vector_call = false;
  bool vector_abi() const { return vector_call && target.windows_x64(); }
  bool microsoft() const { return target.abi == Target::MSVC; }
  // The caller constructs the argument. On MS x64 ownership of the
  // completed class parameter passes to the callee at call entry.
  bool owns_parameter(Ty type) const { return microsoft() && type->object(); }
  bool microsoft_vbases(const Record &r) const;
  // Index of the hidden complete-object flag, counting 'this' at zero.
  std::optional<size_t> vbase_flag(const Function &f) const;
  ir::VectorCall convention(Ty signature, bool member) const;
  ir::VectorCall convention(const Function &f, TypeSystem &types) const {
    if (!vector_abi() && !(target.windows_x64() && f.result &&
                           f.result->object() && f.result->record->intrin_type))
      return {};
    return convention(f.type(types), f.implicit_object());
  }
  ir::Type parameter(Ty type) const;
  CallResult result(Ty type, bool member, bool constructor) const;
  CallResult result(const Function &f) const {
    return result(f.result, f.implicit_object(), f.ctor);
  }
};
} // namespace cf::front
