/* cf-test
purpose = "Piecewise construction deduces distinct argument packs for value and bound"
clauses = ["range.repeat.view","temp.variadic"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <ranges>
#include <tuple>
struct X {
  int n;
  constexpr X(int a, int b) : n(a + b) {}
};
int main() {
  std::ranges::repeat_view<X, unsigned> v(
      std::piecewise_construct, std::make_tuple(18, 22), std::make_tuple(2u));
  return v.front().n + v.size();
}
