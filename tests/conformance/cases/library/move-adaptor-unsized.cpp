/* cf-test
purpose = "Compare with a heterogeneous sentinel that cannot compute distance"
clauses = ["move.sentinel","move.sent.ops"]
mode = "run"
result = 42
hosted = true
*/
#include <iterator>
struct End {
  int *p;
  friend bool operator==(int *i, End e) { return i == e.p; }
};
using M = std::move_iterator<int *>;
using S = std::move_sentinel<End>;
static_assert(std::sentinel_for<S, M>);
static_assert(!std::sized_sentinel_for<S, M>);
int main() {
  int a[] = {21, 21};
  M i(a);
  S s(End{a + 2});
  int n = 0;
  while (s != i)
    n += *i++;
  return n;
}
