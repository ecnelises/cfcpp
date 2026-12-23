/* cf-test
purpose = "Sort in descending order by adapting both iterators of a range"
clauses = ["reverse.iter.nav","alg.sort"]
mode = "run"
result = 42
hosted = true
*/
#include <iterator>
#include <algorithm>
int main() {
  int a[] = {1, 42, 4, 6};
  std::sort(std::rbegin(a), std::rend(a));
  return a[1] == 6 && a[3] == 1 ? a[0] : 0;
}
