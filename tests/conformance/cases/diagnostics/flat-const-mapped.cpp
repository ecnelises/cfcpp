/* cf-test
purpose = "Reject a write through a const mapped reference."
clauses = ["flat.multimap.overview"]
mode = "diagnose"
code = "E.type.modify"
years = [23, 26]
*/
#include <flat_map>
int main() {
  const std::flat_multimap<int, int> m{{1, 2}};
  m.begin()->second = 3; // cf-fail
}
