/* cf-test
purpose = "Retain the original references and left or right tie selection."
clauses = ["alg.min.max"]
mode = "run"
result = 42
hosted = true
*/
#include <algorithm>
#include <type_traits>
#include <functional>
#include <iterator>
int main() {
  int x = 21, y = 21;
  auto r = std::ranges::minmax(x, y);
  return &r.min == &x && &r.max == &y && &std::ranges::max(x, y) == &x &&
                 &std::ranges::min(x, y) == &x
             ? 42
             : 1;
}
