/* cf-test
purpose = "Reject allocator access on an empty node handle."
clauses = ["container.node.observers"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
*/
#include <map>
int main() {
  std::map<int, int> m;
  auto h = m.extract(1);
  h.get_allocator(); // cf-fail
}
