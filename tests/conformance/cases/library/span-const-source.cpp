/* cf-test
purpose = "Array deduction preserves const even for a temporary bound through a const reference."
clauses = ["span.cons","span.deduct"]
mode = "run"
result = 42
hosted = false
*/
#include <span>
constexpr int sum(const int (&a)[2]) {
  std::span s(a);
  static_assert(std::is_same_v<decltype(s), std::span<const int, 2>>);
  return s.front() + s.back();
}
static_assert(sum({40, 2}) == 42);
int main() { return sum({2, 40}); }
