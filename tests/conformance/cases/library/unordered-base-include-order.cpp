/* cf-test
purpose = "Include ordered containers after unordered containers."
clauses = ["unord.map.modifiers","set.overview"]
mode = "run"
result = 42
hosted = true
*/
#include <unordered_map>
#include <map>
#include <set>
int main() {
  std::unordered_map<int, int> m;
  std::set<int> s{20};
  m.try_emplace(1, 22);
  return m.at(1) + *s.begin();
}
