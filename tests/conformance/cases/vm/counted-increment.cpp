/* cf-test
purpose = "Reject increment when no elements remain"
clauses = ["counted.iter.nav"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
cxx26 = {mode = "vm-policy", code = "E.vm.contract"}
*/
#include <iterator>
int main() {
  int a[] = {1, 42};
  std::counted_iterator i(a, 0);
  ++i; // cf-fail
  return 0;
}
