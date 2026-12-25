/* cf-test
purpose = "Exercise random access, signed distances, base access and ordering."
clauses = ["range.elements.overview", "range.elements.view", "range.elements.iterator"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
#include <utility>
using P = std::pair<int, int>;
int main() {
  P a[]{{20, 7}, {2, 1}, {9, 5}, {22, 3}};
  auto v = std::views::keys(a);
  static_assert(std::ranges::random_access_range<decltype(v)>);
  static_assert(!std::ranges::contiguous_range<decltype(v)>);
  auto first = v.begin();
  auto i = 3 + first;
  if (i - first != 3 || first - i != -3 || !(i > first && first <= i)) return 1;
  if ((first + 1).base() != a + 1 || i < first || !(i >= first)) return 2;
  i -= 2;
  i += 1;
  if (*i-- != 9 || *--i != 20) return 3;
  return *i + *(v.end() - 1);
}
