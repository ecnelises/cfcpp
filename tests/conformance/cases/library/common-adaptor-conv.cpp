/* cf-test
purpose = "Convert and assign both alternatives across pointer qualifications"
clauses = ["common.iter.const","common.iter.cmp"]
mode = "run"
result = 42
hosted = true
*/
#include <iterator>
struct End {
  int *p;
  friend constexpr bool operator==(const int *i, End e) { return i == e.p; }
  friend constexpr std::ptrdiff_t operator-(End e, const int *i) {
    return e.p - i;
  }
  friend constexpr std::ptrdiff_t operator-(const int *i, End e) {
    return i - e.p;
  }
};
using C = std::common_iterator<int *, End>;
int main() {
  int a[] = {42, 0};
  C i(a);
  C e(End{a + 2});
  using D = std::common_iterator<const int *, End>;
  D x = i;
  D y = e;
  x = e;
  y = i;
  return x == e && i == y && x - y == 2 ? *y : 0;
}
