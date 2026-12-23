/* cf-test
purpose = "Move both values into a wider min_max_result."
clauses = ["algorithms.results"]
mode = "run"
result = 42
hosted = true
*/
#include <algorithm>
#include <type_traits>
#include <utility>
int main() {
  std::ranges::min_max_result<int> r{2, 40};
  std::ranges::min_max_result<long> s = std::move(r);
  return s.min + s.max;
}
