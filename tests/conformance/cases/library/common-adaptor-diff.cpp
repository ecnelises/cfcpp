/* cf-test
purpose = "Obtain signed distances for all iterator and sentinel combinations"
clauses = ["common.iter.cmp"]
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
  int a[] = {42, 1};
  C i(a);
  C j(a + 1);
  C e(End{a + 2});
  return e - i == 2 && i - e == -2 && j - i == 1 && e - e == 0 && j != i &&
                 e == e
             ? *i
             : 0;
}
