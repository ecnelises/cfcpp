/* cf-test
purpose = "A mixed-state swap and trivial copy assignment retain the selected union values in constant evaluation."
clauses = ["expected.object.swap","expected.object.assign","expr.const"]
mode = "run"
result = 42
years = [23,26]
hosted = true
*/
#include <expected>
constexpr int f() {
  std::expected<int, int> x(21), y(std::unexpect, 21);
  x.swap(y);
  auto c = x;
  c = y;
  return *c + x.error();
}
static_assert(f() == 42);
int main() { return f(); }
