/* cf-test
purpose = "Leave the position unchanged for zero offsets and already reached bounds"
clauses = ["range.iter.op.advance"]
mode = "run"
result = 42
hosted = true
*/
#include <iterator>
int main() {
  int a[] = {0, 42, 0};
  int *p = a + 1;
  auto n = std::ranges::advance(p, 0, a);
  auto r = std::ranges::advance(p, -7, p);
  auto s = std::ranges::advance(p, 9, p);
  return n == 0 && r == -7 && s == 9 ? *p : 0;
}
