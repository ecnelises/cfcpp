/* cf-test
purpose = "Exclude mismatched column lengths from constant evaluation."
clauses = ["flat.map.overview"]
mode = "diagnose"
code = "E.constexpr"
years = [26]
*/
#include <flat_map>
constexpr int test() {
  std::flat_map<int, int> m(std::vector<int>{1}, std::vector<int>{}); // cf-fail
  return m.size();
}
constexpr int n = test();
int main() { return n; }
