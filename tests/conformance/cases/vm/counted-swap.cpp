/* cf-test
purpose = "Reject an exhausted operand of the swap customization point"
clauses = ["counted.iter.cust"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
cxx26 = {mode = "vm-policy", code = "E.vm.contract"}
*/
#include <iterator>
int main() {
  int a[] = {1, 2};
  std::counted_iterator i(a, 1);
  auto j = i + 1;
  std::ranges::iter_swap(i, j); // cf-fail
  return 0;
}
