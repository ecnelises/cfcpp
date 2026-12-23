/* cf-test
purpose = "Reject a sorted range tag before C++26."
clauses = ["flat.set.modifiers"]
mode = "diagnose"
code = "E.overload.none"
years = [23]
*/
#include <flat_set>
int main() {
  int a[]{1, 2};
  std::flat_set<int> s;
  s.insert_range(std::sorted_unique, a); // cf-fail
}
