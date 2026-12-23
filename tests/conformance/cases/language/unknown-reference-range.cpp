/* cf-test
purpose = "Propagate an unknown reference through ranges size and forwarding."
clauses = ["expr.const"]
mode = "run"
result = 42
years = [23,26]
hosted = true
*/
#include <array>
#include <ranges>
template <class R> int f(R &&r) {
  constexpr auto m = std::ranges::size(r);
  return m + 40;
}
int main() {
  std::array<int, 2> a{};
  return f(a);
}
