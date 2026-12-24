/* cf-test
purpose = "Retain the indeterminate state of bytes copied from dynamic storage."
clauses = ["basic.indet", "dcl.attr.indet"]
years = [26]
mode = "vm-ub"
code = "E.vm.ub.uninitialized"
*/
#include <cstring>
int main() {
  int x;
  auto p = new int;
  std::memcpy(&x, p, sizeof(x));
  delete p;
  return x; // cf-fail
}
