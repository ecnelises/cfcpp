#pragma once
#include "front/ast.hpp"

namespace cf::front {
// [expr.const] Evaluate outermost immediate invocations in a fully typed
// expression before runtime lowering. Instantiation may promote its owner.
void resolve_immediate(Context &ctx, Expr root, Function *owner = nullptr);
void check_immediate_result(const Context &ctx, const Variable &value);
} // namespace cf::front
