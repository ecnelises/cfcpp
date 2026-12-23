/* cf-test
purpose = "Permit reordering movable values without a copy constructor"
clauses = ["iterator.cust.swap","alg.req.permutable","alg.req.ind.copy"]
mode = "run"
result = 42
hosted = false
*/
#include <iterator>
struct Only {
  int n;
  Only(int i) : n(i) {}
  Only(Only &&) = default;
  Only &operator=(Only &&) = default;
};
static_assert(!std::indirectly_copyable_storable<Only *, Only *>);
static_assert(std::permutable<Only *>);
int main() {
  Only a{1}, b{42};
  std::ranges::iter_swap(&a, &b);
  return b.n == 1 ? a.n : 0;
}
