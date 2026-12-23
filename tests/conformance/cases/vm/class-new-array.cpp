/* cf-test
purpose = "Reject a scalar delete expression on storage from array new."
clauses = ["expr.new","expr.delete"]
mode = "vm-ub"
code = "E.vm.ub.deallocation"
*/
#include <new>
#include <cstdlib>
int main() {
  auto p = new int[1]{};
  delete p; // cf-fail
}
