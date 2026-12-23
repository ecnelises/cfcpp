/* cf-test
purpose = "Expose a homogeneous counted traversal over an array and the default sentinel"
clauses = ["common.iterator","counted.iterator"]
mode = "run"
result = 42
hosted = true
*/
#include <iterator>
using CI =
    std::common_iterator<std::counted_iterator<int *>, std::default_sentinel_t>;
int main() {
  int a[] = {41, 1};
  CI i(std::counted_iterator<int *>(a, 2));
  CI e(std::default_sentinel);
  int n = 0;
  while (i != e)
    n += *i++;
  return n;
}
