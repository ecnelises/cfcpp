/* cf-test
purpose = "Check extrema for ordinary initializer-list overloads."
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
  auto r = std::minmax({2, 14, 40});
  return r.first == std::min({2, 40}) && r.second == std::max({2, 40})
             ? r.first + r.second
             : 1;
}
