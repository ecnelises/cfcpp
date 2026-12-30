/* cf-test
purpose = "Array-to-pointer conversion allows comparing the first two elements."
clauses = ["expr.spaceship"]
mode = "run"
result = 42
*/
#include <compare>
constexpr int a[2] = {};
static_assert((a <=> a + 1) == std::strong_ordering::less);
int main() { return 42; }
