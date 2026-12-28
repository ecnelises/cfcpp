#pragma once
#include "front/ast.hpp"

namespace cf::front {
std::optional<string> msvc_symbol(const Context &ctx, const Function &f,
                                  const Template *pattern, const Scope *binding,
                                  bool global);
std::optional<string> msvc_symbol(const Context &ctx, const Variable &v);
string msvc_type_name(const Context &ctx, Ty type);
std::optional<string> msvc_parameter_object(const Context &ctx, Ty type,
                                            const ir::Data &image);
} // namespace cf::front
