/* cf-test
purpose = "Move exchange of integers is a nonthrowing constant expression"
clauses = ["concept.swappable"]
mode = "run"
result = 42
hosted = true
*/
#include <concepts>
constexpr int run() {
  int a = 1, b = 42;
  static_assert(noexcept(std::ranges::swap(a, b)));
  std::ranges::swap(a, b);
  return a;
}
static_assert(run() == 42);
int main() { return run(); }
