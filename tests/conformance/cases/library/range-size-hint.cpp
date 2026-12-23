/* cf-test
purpose = "Prefer the exact size to a reservation hint and support a standalone member hint"
clauses = ["range.prim.size.hint","range.approximately.sized"]
mode = "run"
result = 42
hosted = true
years = [26]
*/
#include <ranges>
struct X {
  int a[1];
  int *begin() { return a; }
  int *end() { return a + 1; }
  int reserve_hint() { return 99; }
};
struct Y {
  int reserve_hint() { return 41; }
};
int main() {
  X x{};
  static_assert(std::ranges::approximately_sized_range<X>);
  return std::ranges::reserve_hint(x) + std::ranges::reserve_hint(Y{});
}
