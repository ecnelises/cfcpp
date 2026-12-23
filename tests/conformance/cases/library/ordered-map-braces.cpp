/* cf-test
purpose = "Deduce both map types from braced pairs of nonconst keys."
clauses = ["map.overview"]
mode = "run"
result = 42
hosted = true
*/
#include <map>
#include <type_traits>
#include <utility>
int main() {
  std::map m{std::pair{1, 42}, std::pair{2, 1}};
  static_assert(std::is_same_v<decltype(m), std::map<int, int>>);
  return m.at(1);
}
