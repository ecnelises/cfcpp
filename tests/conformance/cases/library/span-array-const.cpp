/* cf-test
purpose = "The guide for a const array preserves element constness and size."
clauses = ["span.deduct","span.cons"]
mode = "run"
result = 42
hosted = false
*/
#include <span>
int main() {
  const std::array<int, 2> a{40, 2};
  std::span x(a);
  static_assert(std::is_same_v<decltype(x), std::span<const int, 2>>);
  return x[0] + x.back();
}
