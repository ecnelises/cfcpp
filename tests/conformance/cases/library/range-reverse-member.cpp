/* cf-test
purpose = "Select member reverse endpoints even without forward accessors"
clauses = ["range.access.rbegin","range.access.rend"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
struct A {
  int a[2];
  auto rbegin() noexcept { return std::make_reverse_iterator(a + 2); }
  auto rend() noexcept { return std::make_reverse_iterator(a); }
};
int main() {
  A x{{0, 42}};
  static_assert(noexcept(std::ranges::rend(x)));
  return std::ranges::rend(x) - std::ranges::rbegin(x) == 2
             ? *std::ranges::rbegin(x)
             : 0;
}
