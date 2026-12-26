#pragma once
#include "front/ast.hpp"

namespace cf::front {
std::optional<string> msvc_symbol(const Function &f);
std::optional<string> msvc_symbol(const Variable &v);
} // namespace cf::front
