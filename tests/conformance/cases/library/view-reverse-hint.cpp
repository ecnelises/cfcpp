/* cf-test
purpose = "A reverse view forwards reserve estimates without requiring a sized source"
clauses = ["range.reverse.view", "range.prim.size.hint"]
mode = "run"
result = 42
hosted = true
years = [26]
*/
#include <list>
#include <ranges>
struct R {
  std::list<int> a{1, 2};
  auto begin() { return a.begin(); }
  auto end() { return a.end(); }
  unsigned reserve_hint() const { return 21; }
};
int main() {
  R r;
  auto v = std::views::reverse(r);
  static_assert(!std::ranges::sized_range<decltype(v)>);
  const auto& cv = v;
  return v.reserve_hint() + cv.reserve_hint();
}
