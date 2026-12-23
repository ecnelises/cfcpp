/* cf-test
purpose = "Deduce map types from a list of unqualified pairs."
clauses = ["unord.map.overview"]
mode = "run"
result = 42
hosted = true
*/
#include <unordered_map>
#include <utility>
int main() {
  std::unordered_map m{std::pair{1, 20}, std::pair{2, 22}};
  return m[1] + m[2];
}
