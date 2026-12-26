/* cf-test
purpose = "Reject advancing beyond the count even when the pointer would remain valid"
clauses = ["counted.iter.nav"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
cxx26 = {mode = "vm-policy", code = "E.vm.contract"}
*/
#include <iterator>
int main() {
  int a[] = {1, 42};
  std::counted_iterator i(a, 1);
  i += 2; // cf-fail
  return 0;
}
