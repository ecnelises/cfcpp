/* cf-test
purpose = "Avoid an invented size for an unsized sentinel"
clauses = ["range.subrange","range.sized"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
namespace r = std::ranges;
struct End {
  int *p;
  friend constexpr bool operator==(int *i, End e) { return i == e.p; }
};
using S = r::subrange<int *, End>;
static_assert(!r::sized_range<S>);
static_assert(r::view<S>);
int main() {
  int a[]{39, 2, 3};
  S s(a, End{a + 3});
  return r::distance(s) + s.front();
}
