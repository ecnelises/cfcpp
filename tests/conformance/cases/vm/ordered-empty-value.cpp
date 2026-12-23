/* cf-test
purpose = "Reject value access on an empty set node."
clauses = ["container.node.observers"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
*/
#include <set>
int main() {
  std::set<int> s;
  auto h = s.extract(1);
  return h.value(); // cf-fail
}
