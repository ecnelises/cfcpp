/* cf-test
purpose = "C++26 allows construction and observation of bad_expected_access in a constant expression."
clauses = ["expected.bad","expr.const"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <expected>
constexpr int f() {
  std::bad_expected_access<int> e(42);
  return e.error();
}
static_assert(f() == 42);
int main() { return f(); }
