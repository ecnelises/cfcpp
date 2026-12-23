/* cf-test
purpose = "Preserve both references for equivalent arguments to minmax."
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
  auto p = std::minmax(x, y);
  return &p.first == &x && &p.second == &y ? 42 : 1;
}
