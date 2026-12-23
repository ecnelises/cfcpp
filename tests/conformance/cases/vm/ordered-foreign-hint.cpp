/* cf-test
purpose = "Reject a hint from another map."
clauses = ["associative.reqmts"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
*/
#include <map>
int main() {
  std::map<int, int> m, n;
  m.emplace_hint(n.end(), 1, 42); // cf-fail
}
