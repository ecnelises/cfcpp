/* cf-test
purpose = "Reject deletion of an array through an unrelated element type."
clauses = ["expr.new","expr.delete"]
mode = "vm-ub"
code = "E.vm.ub.deallocation"
*/
#include <new>
#include <cstdlib>
int main() {
  auto p = new char[8];
  delete[] reinterpret_cast<unsigned char *>(p); // cf-fail
}
