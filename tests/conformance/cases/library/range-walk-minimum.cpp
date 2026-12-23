/* cf-test
purpose = "Compute the remainder of the minimum signed displacement without negating it"
clauses = ["range.iter.op.advance"]
mode = "run"
result = 42
hosted = true
*/
#include <iterator>
#include <limits>
int main() {
  int a[] = {42, 1, 2};
  auto p = a + 3;
  constexpr auto n = std::numeric_limits<std::ptrdiff_t>::min();
  auto rem = std::ranges::advance(p, n, a);
  return p == a && rem == n + 3 ? *p : 0;
}
