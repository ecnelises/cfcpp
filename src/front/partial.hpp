#pragma once
#include "front/ast.hpp"
#include <compare>

namespace cf::front {
class Parser;
// nullopt identifies a declarator whose dependent components cannot be
// represented by the structural comparison. Unordered means that deduction
// actually failed in both directions.
std::optional<std::partial_ordering>
order_call_templates(Parser &parser, const Function &first,
                     const Function &second, size_t arguments);
} // namespace cf::front
