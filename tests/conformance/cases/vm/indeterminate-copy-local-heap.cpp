/* cf-test
purpose = "Copy erroneous bytes to dynamic storage without changing their category."
clauses = ["basic.indet", "dcl.attr.indet"]
years = [26]
mode = "vm-erroneous"
code = "E.vm.erroneous.uninitialized"
*/
#include <cstring>
int main() {
  int x;
  auto p = new int;
  std::memcpy(p, &x, sizeof(x));
  return *p; // cf-fail
}
