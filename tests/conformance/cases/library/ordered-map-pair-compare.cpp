/* cf-test
purpose = "Deduce map comparator type from a descending order."
clauses = ["map.overview"]
mode = "run"
result = 42
hosted = true
*/
#include <map>
#include <functional>
#include <utility>
int main() {
  std::pair<int, int> p[] = {{1, 21}, {2, 42}};
  std::map m(p, p + 2, std::greater<int>{});
  return m.begin()->second;
}
