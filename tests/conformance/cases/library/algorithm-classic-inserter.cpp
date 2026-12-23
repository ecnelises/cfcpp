/* cf-test
purpose = "Use the final emitted element on forward input with an output-only iterator."
clauses = ["alg.unique"]
mode = "run"
result = 42
hosted = true
*/
#include <algorithm>
#include <type_traits>
#include <functional>
#include <iterator>
#include <compare>
#include <vector>
int main() {
  int a[] = {40, 40, 2, 2};
  std::vector<int> b;
  std::unique_copy(a, a + 4, std::back_inserter(b));
  return b.size() == 2 ? b[0] + b[1] : 1;
}
