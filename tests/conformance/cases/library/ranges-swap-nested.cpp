/* cf-test
purpose = "Nested arrays recursively propagate a nonthrowing element exchange"
clauses = ["concept.swappable"]
mode = "run"
result = 42
hosted = true
*/
#include <concepts>
int main() {
  int a[2][2] = {{1, 2}, {3, 4}};
  int b[2][2] = {{5, 6}, {7, 42}};
  static_assert(noexcept(std::ranges::swap(a, b)));
  std::ranges::swap(a, b);
  return a[1][1];
}
