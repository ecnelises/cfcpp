/* cf-test
purpose = "Switch alternatives with copy assignment then call the arrow operator"
clauses = ["common.iter.const","common.iter.access"]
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
  int n = 42;
  C x;
  C last(End{&n + 1});
  C first(&n);
  x = last;
  if (x != last)
    return 0;
  x = first;
  return x.operator->() == &n ? *x : 0;
}
