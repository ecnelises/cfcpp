#pragma once
#include "front/ast.hpp"

namespace cf::front {
string msvc_name_digest(string_view name);
std::optional<string> msvc_symbol(const Context &ctx, const Function &f,
                                  const Template *pattern, const Scope *binding,
                                  bool global);
std::optional<string> msvc_symbol(const Context &ctx, const Variable &v);
// For a class with virtual bases, the regular Microsoft destructor
// destroys a base subobject. A distinct entry owns the virtual bases.
std::optional<string> msvc_vbase_destructor(const Context &ctx,
                                            const Function &f);
string msvc_type_name(const Context &ctx, Ty type);
std::optional<string> msvc_parameter_object(const Context &ctx, Ty type,
                                            const ir::Data &image);
} // namespace cf::front
