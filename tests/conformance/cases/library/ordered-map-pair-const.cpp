/* cf-test
purpose = "Remove key constness when deducing a map from its value type."
clauses = ["map.overview"]
mode = "run"
result = 42
hosted = true
*/
#include <map>
#include <type_traits>
#include <utility>
int main() {
  std::pair<const int, int> p[] = {{1, 42}, {2, 21}};
  std::map m(p, p + 2);
  static_assert(std::is_same_v<decltype(m), std::map<int, int>>);
  return m.at(1);
}
