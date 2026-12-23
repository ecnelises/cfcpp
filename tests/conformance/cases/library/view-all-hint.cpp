/* cf-test
purpose = "Forward approximate sizes through borrowing and owning views"
clauses = ["range.owning.view","range.ref.view"]
mode = "run"
result = 42
hosted = true
years = [26]
*/
#include <ranges>
namespace r = std::ranges;
struct R {
  int *p;
  int *begin() { return p; }
  std::unreachable_sentinel_t end() { return {}; }
  unsigned reserve_hint() { return 21; }
};
int main() {
  int a[]{42};
  R x{a};
  auto s = std::views::all(x);
  auto t = std::views::all(R{a});
  return s.reserve_hint() + r::reserve_hint(t);
}
