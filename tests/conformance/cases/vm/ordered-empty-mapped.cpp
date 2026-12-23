/* cf-test
purpose = "Reject mapped access on an empty map node."
clauses = ["container.node.observers"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
*/
#include <map>
int main() {
  std::map<int, int> m;
  auto h = m.extract(1);
  return h.mapped(); // cf-fail
}
