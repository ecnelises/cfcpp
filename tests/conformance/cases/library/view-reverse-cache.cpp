/* cf-test
purpose = "A non-common reverse view caches the located end position but does not propagate the cache on copy"
clauses = ["range.reverse.view"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
struct End {
  int* p;
  friend bool operator==(int* i, End s) { return i == s.p; }
};
struct R {
  int a[2]{1, 21};
  int starts = 0;
  int* begin() { ++starts; return a; }
  End end() { return {a + 2}; }
};
int main() {
  R r;
  auto v = r | std::views::reverse;
  static_assert(!std::ranges::range<const decltype(v)>);
  int n = *v.begin();
  v.begin();
  auto other = v;
  n += *other.begin();
  return r.starts == 2 ? n : 0;
}
