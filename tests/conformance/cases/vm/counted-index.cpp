/* cf-test
purpose = "Reject indexing past the counted range within a larger array"
clauses = ["counted.iter.elem"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
*/
#include <iterator>
int main() {
  int a[] = {1, 42};
  std::counted_iterator i(a, 1);
  return i[1]; // cf-fail
}
