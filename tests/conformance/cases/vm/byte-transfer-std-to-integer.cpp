/* cf-test
purpose = "Forward the diagnostic from a byte library conversion to the caller."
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
  return std::to_integer<int>(y); // cf-fail
}
