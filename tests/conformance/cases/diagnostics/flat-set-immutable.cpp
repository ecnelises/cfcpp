/* cf-test
purpose = "Reject a write through a set iterator."
clauses = ["flat.set.overview"]
mode = "diagnose"
code = "E.type.modify"
years = [23, 26]
*/
#include <flat_set>
int main() {
  std::flat_set<int> s{1, 2};
  *s.begin() = 4; // cf-fail
}
