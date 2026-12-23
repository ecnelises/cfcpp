/* cf-test
purpose = "Reject a negative displacement that exceeds the remaining count"
clauses = ["counted.iter.nav"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
*/
#include <iterator>
int main() {
  int a[] = {1, 42};
  std::counted_iterator i(a, 1);
  i -= -2; // cf-fail
  return 0;
}
