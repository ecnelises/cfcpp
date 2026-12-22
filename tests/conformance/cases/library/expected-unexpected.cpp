/* cf-test
purpose = "Unexpected deduction, heterogeneous equality and argument-dependent swap are available in constant evaluation."
clauses = ["expected.un.cons","expected.un.eq","expected.un.swap","expected.un.obs"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <expected>
constexpr bool test() {
  std::unexpected x(42);
  std::unexpected<int> y(std::in_place, 1);
  using std::swap;
  swap(x, y);
  return x == std::unexpected(1L) && y.error() == 42;
}
static_assert(test());
int main() { return test() ? 42 : 1; }
