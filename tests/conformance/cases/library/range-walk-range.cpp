/* cf-test
purpose = "Navigate both ways from the middle of a vector"
clauses = ["range.iter.op.next","range.iter.op.prev","range.iter.op.distance"]
mode = "run"
result = 42
hosted = true
*/
#include <iterator>
#include <vector>
int main() {
  std::vector<int> v{10, 20, 12};
  auto n = std::ranges::distance(v);
  auto p = std::ranges::prev(v.end(), 2);
  return n == 3 && *p == 20 ? *p + *std::ranges::next(p) + *std::ranges::prev(p)
                            : 0;
}
