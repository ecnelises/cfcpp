/* cf-test
purpose = "Pair copy assignment is deleted when a const element cannot be assigned"
clauses = ["pairs.pair"]
mode = "diagnose"
code = "E.overload.deleted"
*/
#include <utility>
int main() {
  std::pair<const int, int> p(0, 0), q(1, 2);
  p = q; // cf-fail
}
