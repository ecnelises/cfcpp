/* cf-test
purpose = "Reject a multiset tag on a unique-key sorted constructor."
clauses = ["flat.set.cons"]
mode = "diagnose"
code = "E.overload.none"
years = [23, 26]
*/
#include <flat_set>
int main() {
  std::flat_set<int> s(std::sorted_equivalent, {1, 2}); // cf-fail
}
