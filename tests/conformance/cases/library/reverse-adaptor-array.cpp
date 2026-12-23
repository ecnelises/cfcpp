/* cf-test
purpose = "Expose constant and mutable reverse access for nonempty and zero-sized arrays"
clauses = ["iterator.range","array"]
mode = "run"
result = 42
hosted = true
*/
#include <iterator>
#include <array>
constexpr int run() {
  std::array<int, 3> a{1, 40, 1};
  std::array<int, 0> z{};
  auto i = std::rbegin(a);
  *i = 2;
  const auto &ca = a;
  return z.rbegin() == z.rend() && a.crbegin() == ca.rbegin() &&
                 std::crend(a) == std::rend(ca)
             ? *std::crbegin(a) + a.rbegin()[1]
             : 0;
}
static_assert(run() == 42);
int main() { return run(); }
