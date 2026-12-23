/* cf-test
purpose = "Reject a negative count at construction"
clauses = ["counted.iter.const"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
*/
#include <iterator>
int main() {
  int n = 1;
  std::counted_iterator<int *> i(&n, -1); // cf-fail
  return 0;
}
