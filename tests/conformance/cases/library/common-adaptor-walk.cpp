/* cf-test
purpose = "Traverse from an iterator to its distinct sentinel in constant evaluation"
clauses = ["common.iter.nav","common.iter.cmp"]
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
constexpr int f() {
  int a[] = {20, 22};
  C i(a);
  C e(End{a + 2});
  int n = 0;
  while (i != e)
    n += *i++;
  return n;
}
static_assert(f() == 42);
int main() { return f(); }
