/* cf-test
purpose = "Reject an erase position owned by a different set."
clauses = ["associative.reqmts"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
*/
#include <set>
int main() {
  std::set<int> s{20}, t{22};
  s.erase(t.begin()); // cf-fail
}
