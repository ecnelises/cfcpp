/* cf-test
purpose = "Exclude replacement sequences of unequal lengths from constant evaluation."
clauses = ["flat.map.modifiers"]
mode = "diagnose"
code = "E.constexpr"
years = [26]
*/
#include <flat_map>
constexpr int test() {
  std::flat_map<int, int> m;
  m.replace(std::vector<int>{}, std::vector<int>{2}); // cf-fail
  return m.size();
}
constexpr int n = test();
int main() { return n; }
