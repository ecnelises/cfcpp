/* cf-test
purpose = "Converting a copied std::byte to an integer needs a value."
clauses = ["basic.indet", "cstddef.syn"]
mode = "vm-ub"
code = "E.vm.ub.uninitialized"
[cxx26]
mode = "vm-erroneous"
code = "E.vm.erroneous.uninitialized"
*/
#include <cstddef>
int main() {
  std::byte b;
  auto y = b;
  return static_cast<int>(y); // cf-fail
}
