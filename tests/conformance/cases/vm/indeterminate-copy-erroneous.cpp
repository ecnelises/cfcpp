/* cf-test
purpose = "Overwrite indeterminate storage with erroneous bytes from a local."
clauses = ["basic.indet", "dcl.attr.indet"]
years = [26]
mode = "vm-erroneous"
code = "E.vm.erroneous.uninitialized"
*/
#include <cstring>
int main() {
  int x, y [[indeterminate]];
  std::memcpy(&y, &x, sizeof(x));
  return y; // cf-fail
}
