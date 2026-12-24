/* cf-test
purpose = "Byte enum comparison reads the operands."
clauses = ["basic.indet", "expr.eq", "cstddef.syn"]
mode = "vm-ub"
code = "E.vm.ub.uninitialized"
[cxx26]
mode = "vm-erroneous"
code = "E.vm.erroneous.uninitialized"
*/
#include <cstddef>
int main() {
  std::byte b;
  return b == std::byte{0}; // cf-fail
}
