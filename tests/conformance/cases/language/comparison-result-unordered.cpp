/* cf-test
purpose = "Comparing an unordered operand on either side is a constant expression."
clauses = ["expr.spaceship", "expr.const"]
mode = "run"
result = 42
*/
#include <compare>
#include <bit>
constexpr double x = std::bit_cast<double>(0x7ff8000000000000ULL);
static_assert((1.0 <=> x) == std::partial_ordering::unordered);
static_assert((x <=> 1.0) == std::partial_ordering::unordered);
int main() { return (x <=> x) != 0 ? 42 : 1; }
