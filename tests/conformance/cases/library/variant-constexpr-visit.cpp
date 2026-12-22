/* cf-test
purpose = "A visit can invoke the selected constexpr visitor in a constant expression"
clauses = ["variant.visit"]
mode = "constexpr"
*/
#include <variant>
constexpr int f() {
  std::variant<int, long> x = 41L;
  return std::visit([](auto y) { return int(y) + 1; }, x);
}
static_assert(f() == 42);
