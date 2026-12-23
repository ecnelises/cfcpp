/* cf-test
purpose = "Taking a prefix replaces a distinct sentinel by a matching iterator"
clauses = ["range.take.overview","range.subrange"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <ranges>
struct S {
  int *p;
  friend bool operator==(int *a, S b) { return a == b.p; }
};
int main() {
  int a[]{40, 2, 11};
  std::ranges::subrange<int *, S, std::ranges::subrange_kind::sized> r(
      a, S{a + 3}, 3);
  auto v = r | std::views::take(2);
  static_assert(std::same_as<decltype(v), std::ranges::subrange<int *>>);
  return v.front() + v.back();
}
