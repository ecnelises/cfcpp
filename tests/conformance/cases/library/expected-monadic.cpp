/* cf-test
purpose = "Transform and and_then compose in constant evaluation while allowing the value type to change."
clauses = ["expected.object.monadic"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <expected>
constexpr int f() {
  std::expected<int, int> x(6);
  auto a = x.transform([](int n) { return n * 2; });
  auto b = a.and_then([](int n) { return std::expected<long, int>(n + 30); });
  return b.value();
}
static_assert(f() == 42);
int main() { return f(); }
