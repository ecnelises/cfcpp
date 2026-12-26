/* cf-test
purpose = "Attribute the precondition failure through the move customization point"
clauses = ["counted.iter.cust"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
cxx26 = {mode = "vm-policy", code = "E.vm.contract"}
*/
#include <iterator>
int main() {
  int a[] = {1, 42};
  std::counted_iterator i(a, 0);
  return std::ranges::iter_move(i); // cf-fail
}
