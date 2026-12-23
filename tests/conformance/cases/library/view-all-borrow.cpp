/* cf-test
purpose = "Preserve borrowed traversal of a non-view temporary"
clauses = ["range.all","range.range"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
namespace r = std::ranges;
struct R {
  int *p;
  int *begin() { return p; }
  int *end() { return p + 2; }
};
template <> inline constexpr bool std::ranges::enable_borrowed_range<R> = true;
int main() {
  int a[]{40, 2};
  auto t = std::views::all(R{a});
  static_assert(r::borrowed_range<decltype(t)>);
  return t.front() + t.size();
}
