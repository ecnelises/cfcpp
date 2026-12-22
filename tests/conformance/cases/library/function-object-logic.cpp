/* cf-test
purpose = "Transparent logical and bitwise operators support distinct operand types and unary transforms"
clauses = ["logical.operations","bitwise.operations"]
mode = "constexpr"
*/
#include <functional>
static_assert(std::logical_and<>{}(true, 1) && std::logical_or<>{}(0, 1L));
static_assert(std::logical_not<>{}(0));
static_assert(std::bit_and<>{}(63, 42L) == 42 && std::bit_or<>{}(40, 2L) == 42);
static_assert(std::bit_xor<>{}(43L, 1) == 42 && std::bit_not<>{}(-43) == 42);
