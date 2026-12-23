/* cf-test
purpose = "Reject delete on a pointer obtained directly from malloc."
clauses = ["expr.new","expr.delete"]
mode = "vm-ub"
code = "E.vm.ub.deallocation"
*/
#include <new>
#include <cstdlib>
int main() {
  auto p = static_cast<int *>(std::malloc(sizeof(int)));
  delete p; // cf-fail
}
