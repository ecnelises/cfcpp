/* cf-test
purpose = "Forward iter_swap and iter_move through the iterator alternative"
clauses = ["common.iter.cust"]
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
  int a[] = {42, 0};
  C i(a);
  C j(a + 1);
  std::ranges::iter_swap(i, j);
  return *i == 0 ? std::ranges::iter_move(j) : 0;
}
static_assert(f() == 42);
int main() { return f(); }
