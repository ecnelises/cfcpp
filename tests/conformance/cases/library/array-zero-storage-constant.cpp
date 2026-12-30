/* cf-test
purpose = "Compare the endpoints of a constant empty array initialized with nested braces."
clauses = ["array.zero", "expr.const"]
mode = "run"
result = 42
*/
#include <array>
constexpr std::array<int, 0> a{{}};
static_assert(a.begin() == a.end());
int main() { return 42; }
