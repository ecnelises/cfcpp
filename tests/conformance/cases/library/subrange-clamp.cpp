/* cf-test
purpose = "Clamp forward traversal to a sentinel and restore the length"
clauses = ["range.subrange.access"]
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
int main() {
  int a[]{40, 2};
  r::subrange s(a, End{a + 2}, 2u);
  s.advance(100);
  if (!s.empty() || s.size() != 0)
    return 1;
  auto p = s.prev(2);
  return p.front() + p.size();
}
