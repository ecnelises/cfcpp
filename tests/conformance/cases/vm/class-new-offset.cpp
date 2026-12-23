/* cf-test
purpose = "Detect deletion of a pointer to an interior array element."
clauses = ["expr.new","expr.delete"]
mode = "vm-ub"
code = "E.vm.ub.deallocation"
*/
#include <new>
#include <cstdlib>
int main() {
  auto p = new int[4]{};
  delete[] (p + 1); // cf-fail
}
