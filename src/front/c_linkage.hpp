#pragma once
#include "front/ast.hpp"

namespace cf::front {
// [dcl.link] Distinct namespace declarations can refer to one entity.
// Keep their individual scopes for visibility and default arguments.
// Context::check_c_name checks type agreement before lookup combines them.
template <class Declaration>
bool same_entity(const Declaration *a, const Declaration *b) {
  return a == b || (a && b && a->c_link && b->c_link &&
                    !a->symbol.empty() && a->symbol == b->symbol);
}
} // namespace cf::front
