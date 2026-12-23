/* cf-test
purpose = "Reject copy construction of an extracted set node handle."
clauses = ["container.node.cons"]
mode = "diagnose"
code = "E.copy.deleted"
*/
#include <set>
void f(std::set<int> &s) {
  auto h = s.extract(1);
  auto j = h; // cf-fail
}
