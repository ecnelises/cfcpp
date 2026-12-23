/* cf-test
purpose = "Cap the traversal category at forward and propagate the pointer type"
clauses = ["common.iter.types"]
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
static_assert(std::forward_iterator<C>);
static_assert(!std::bidirectional_iterator<C>);
static_assert(std::sized_sentinel_for<C, C>);
static_assert(std::same_as<typename std::iterator_traits<C>::pointer, int *>);
int main() { return 42; }
