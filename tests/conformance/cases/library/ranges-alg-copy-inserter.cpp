/* cf-test
purpose = "Return a usable output iterator after appending to a vector."
clauses = ["alg.copy"]
mode = "run"
result = 42
hosted = true
*/
#include <algorithm>
#include <type_traits>
#include <utility>
#include <vector>
int main() {
  int a[] = {40, 2};
  std::vector<int> b;
  auto r = std::ranges::copy(a, std::back_inserter(b));
  *r.out = 3;
  return b.size() == 3 && b[2] == 3 ? b[0] + b[1] : 1;
}
