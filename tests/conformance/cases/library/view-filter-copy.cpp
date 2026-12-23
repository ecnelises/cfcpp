/* cf-test
purpose = "Do not retain a cached iterator pointing into a different copy of a single-element view."
clauses = ["range.filter.view","range.single"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
#include <type_traits>
int main() {
  auto v =
      std::views::single(42) | std::views::filter([](int x) { return x > 0; });
  int *p = &*v.begin();
  auto w = v;
  int *q = &*w.begin();
  *p = 7;
  return p != q ? *q : 1;
}
