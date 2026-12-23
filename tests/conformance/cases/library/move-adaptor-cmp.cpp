/* cf-test
purpose = "Compare and subtract move iterators across pointee qualifications"
clauses = ["move.iter.op.comp","move.iter.nonmember"]
mode = "run"
result = 42
hosted = true
*/
#include <iterator>
int main() {
  int a[] = {41, 1};
  std::move_iterator x(a);
  std::move_iterator<const int *> y(a + 2);
  auto p = y;
  p = x;
  return x < y && y > x && x <= y && y >= x && x != y && p == x &&
                 (x <=> y) < 0 && y - x == 2
             ? *x + *(y - 1)
             : 0;
}
