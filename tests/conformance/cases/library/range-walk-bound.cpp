/* cf-test
purpose = "Stop before crossing a bound in next and prev"
clauses = ["range.iter.op.next","range.iter.op.prev"]
mode = "run"
result = 42
hosted = true
*/
#include <iterator>
int main() {
  int a[] = {42, 2, 1};
  auto p = std::ranges::next(a, a + 3);
  auto q = std::ranges::prev(p, 4, a);
  return std::ranges::prev(p) == a + 2 && std::ranges::next(q) == a + 1 &&
                 std::ranges::next(q, 4, p) == p
             ? *q
             : 0;
}
