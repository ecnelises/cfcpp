/* cf-test
purpose = "Copy an empty array in a constant expression without copying an element."
clauses = ["array.zero", "expr.const"]
mode = "run"
result = 42
*/
#include <array>
struct X {
  X(const X &) = delete;
};
constexpr std::array<X, 0> a{{}};
constexpr auto b = a;
static_assert(b.size() == 0);
int main() { return 42; }
