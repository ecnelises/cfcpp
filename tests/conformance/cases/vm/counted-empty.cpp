/* cf-test
purpose = "Reject dereference when no elements remain"
clauses = ["counted.iter.elem"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
cxx26 = {mode = "vm-policy", code = "E.vm.contract"}
*/
#include <iterator>
int main() {
  int a[] = {1, 42};
  std::counted_iterator i(a, 0);
  return *i; // cf-fail
}
