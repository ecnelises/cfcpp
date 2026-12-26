/* cf-test
purpose = "Reject a negative count at construction"
clauses = ["counted.iter.const"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
cxx26 = {mode = "vm-policy", code = "E.vm.contract"}
*/
#include <iterator>
int main() {
  int n = 1;
  std::counted_iterator<int *> i(&n, -1); // cf-fail
  return 0;
}
