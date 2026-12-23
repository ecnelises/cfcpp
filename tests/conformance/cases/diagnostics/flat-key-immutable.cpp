/* cf-test
purpose = "Reject a write through a map key reference."
clauses = ["flat.map.overview"]
mode = "diagnose"
code = "E.type.modify"
years = [23, 26]
*/
#include <flat_map>
int main() {
  std::flat_map<int, int> m{{1, 2}};
  m.begin()->first = 4; // cf-fail
}
