/* cf-test
purpose = "Respect disable_sized_range for member and non-member candidates before subtraction"
clauses = ["range.sized","range.prim.size"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
struct R {
  int a[2];
  int *begin() { return a; }
  int *end() { return a + 2; }
  int size() { return 77; }
  friend int size(R &) { return 55; }
};
template <> inline constexpr bool std::ranges::disable_sized_range<R> = true;
int main() {
  R r{{40, 2}};
  return std::ranges::size(r) == 2 ? *std::ranges::begin(r) + r.a[1] : 0;
}
