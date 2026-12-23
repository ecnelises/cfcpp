/* cf-test
purpose = "Reverse the sense of comparisons and compute distances between mixed iterator types"
clauses = ["reverse.iter.cmp","reverse.iter.nonmember"]
mode = "run"
result = 42
hosted = true
*/
#include <iterator>
int main() {
  int a[] = {42, 9};
  std::reverse_iterator x(a + 2);
  std::reverse_iterator<const int *> y(a);
  return x < y && y > x && x <= y && y >= x && x != y && x == x &&
                 (x <=> y) < 0 && y - x == 2
             ? *(1 + x)
             : 0;
}
