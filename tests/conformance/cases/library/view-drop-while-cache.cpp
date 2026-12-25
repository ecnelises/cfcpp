/* cf-test
purpose = "A forward base caches the first failure across repeated calls to begin and preserves its end iterator."
clauses = ["range.drop.while.overview", "range.drop.while.view"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
int calls = 0;
struct Less {
  int limit;
  bool operator()(int n) const { ++calls; return n < limit; }
};
int main() {
  int a[]{1, 5, 42, 1};
  std::ranges::drop_while_view v(a, Less{40});
  static_assert(std::ranges::contiguous_range<decltype(v)>);
  static_assert(!std::ranges::range<const decltype(v)>);
  auto last = v.end();
  if (calls || v.pred().limit != 40 || last != a + 4) return 1;
  auto first = v.begin();
  auto again = v.begin();
  return calls == 3 && first == again && v.base().begin() == a ? *first : 2;
}
