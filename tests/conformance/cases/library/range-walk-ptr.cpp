/* cf-test
purpose = "Report the residual displacement after moving in both directions to a bound"
clauses = ["range.iter.op.advance","range.iter.op.next"]
mode = "run"
result = 42
hosted = true
*/
#include <iterator>
constexpr int f() {
  int a[] = {1, 10, 42};
  auto p = a;
  std::ranges::advance(p, 1);
  auto rem = std::ranges::advance(p, 4, a + 3);
  auto back = std::ranges::advance(p, -5, a);
  return rem == 2 && back == -2 && p == a ? *std::ranges::next(p, 2) : 0;
}
static_assert(f() == 42);
int main() { return f(); }
