/* cf-test
purpose = "A default constructed counted iterator has no remaining elements"
clauses = ["counted.iter.const","counted.iter.cmp","unreachable.sentinel"]
mode = "run"
result = 42
hosted = true
*/
#include <iterator>
int main() {
  std::counted_iterator<int *> i;
  return std::default_sentinel == i && i.count() == 0 && i.base() == nullptr &&
                 std::unreachable_sentinel != i
             ? 42
             : 0;
}
