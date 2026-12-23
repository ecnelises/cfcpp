/* cf-test
purpose = "Reconstruct a copyable but non-assignable element on assignment"
clauses = ["range.single.view"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
namespace r = std::ranges;
struct A {
  int n;
  A(int i) : n(i) {}
  A(const A &) = default;
  A &operator=(const A &) = delete;
};
int main() {
  r::single_view<A> x(std::in_place, 42), y(std::in_place, 1);
  static_assert(std::copyable<decltype(x)>);
  y = x;
  return y.front().n;
}
