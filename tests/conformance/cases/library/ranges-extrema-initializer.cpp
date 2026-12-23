/* cf-test
purpose = "Check extrema for the range initializer-list overloads."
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
  auto r = std::ranges::minmax({2, 14, 40});
  return r.min == std::ranges::min({2, 40}) &&
                 r.max == std::ranges::max({2, 40})
             ? r.min + r.max
             : 1;
}
