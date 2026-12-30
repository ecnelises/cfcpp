/* cf-test
purpose = "A category object can be returned from a function without changing its value."
clauses = ["expr.spaceship"]
mode = "run"
result = 42
*/
#include <compare>
auto cmp(int a, int b) noexcept { return a <=> b; }
int main() { return cmp(4, 2) == std::strong_ordering::greater ? 42 : 1; }
