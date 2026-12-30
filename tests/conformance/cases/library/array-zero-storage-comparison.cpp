/* cf-test
purpose = "Compare arrays made with flat and nested braces."
clauses = ["array.zero", "array.special"]
mode = "run"
result = 42
*/
#include <array>
constexpr std::array<int, 0> a{{}}, b{};
static_assert(a == b);
int main() { return a == b ? 42 : 0; }
