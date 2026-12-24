/* cf-test
purpose = "Detect the final indeterminate byte after erroneous bytes."
clauses = ["basic.indet", "dcl.attr.indet"]
years = [26]
mode = "vm-ub"
code = "E.vm.ub.uninitialized"
*/
#include <cstring>
int main() {
  int x [[indeterminate]], y;
  std::memcpy(reinterpret_cast<char *>(&y) + 3, &x, 1);
  return y; // cf-fail
}
