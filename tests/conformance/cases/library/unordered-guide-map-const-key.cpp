/* cf-test
purpose = "Remove const from keys deduced through stored entries."
clauses = ["unord.map.overview"]
mode = "run"
result = 42
hosted = true
*/
#include <unordered_map>
#include <type_traits>
#include <utility>
int main() {
  std::pair<const int, int> a[] = {{1, 20}, {2, 22}};
  std::unordered_map m(a, a + 2);
  static_assert(std::is_same_v<decltype(m), std::unordered_map<int, int>>);
  return m[1] + m[2];
}
