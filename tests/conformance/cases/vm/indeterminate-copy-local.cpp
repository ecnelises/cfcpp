/* cf-test
purpose = "Keep indeterminate bytes on a representation copy between local objects."
clauses = ["basic.indet", "dcl.attr.indet"]
years = [26]
mode = "vm-ub"
code = "E.vm.ub.uninitialized"
*/
#include <cstring>
int main() {
  int x [[indeterminate]], y;
  std::memcpy(&y, &x, sizeof(x));
  return y; // cf-fail
}
