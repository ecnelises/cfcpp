/* cf-test
purpose = "A dropped subrange with an unsized sentinel updates its stored size"
clauses = ["range.drop.overview","range.subrange"]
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
  int a[]{3, 40, 2};
  std::ranges::subrange<int *, S, std::ranges::subrange_kind::sized> r(
      a, S{a + 3}, 3);
  auto v = r | std::views::drop(1);
  static_assert(std::same_as<decltype(v), decltype(r)>);
  return v.front() + v.size();
}
