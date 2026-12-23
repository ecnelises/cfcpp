/* cf-test
purpose = "Use equality for a forward range with a heterogeneous unsized sentinel"
clauses = ["range.prim.empty","range.prim.data","range.sized"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
struct End {
  int *p;
  friend bool operator==(int *i, End s) { return i == s.p; }
};
struct R {
  int a[1];
  int *begin() { return a; }
  End end() { return {a + 1}; }
};
static_assert(std::ranges::forward_range<R> && !std::ranges::sized_range<R> &&
              !std::ranges::common_range<R>);
int main() {
  R r{{42}};
  return std::ranges::empty(r) ? 0 : *std::ranges::data(r);
}
