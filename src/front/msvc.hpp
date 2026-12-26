#pragma once
#include "front/ast.hpp"

namespace cf::front {
std::optional<string> msvc_symbol(const Context &ctx, const Function &f,
                                  const Template *pattern,
                                  const Scope *binding);
std::optional<string> msvc_symbol(const Context &ctx, const Variable &v);
} // namespace cf::front
