/* cf-test
purpose = "Preserve the state through two permitted byte conversions."
clauses = ["basic.indet", "cstddef.syn", "expr.static.cast"]
mode = "vm-ub"
code = "E.vm.ub.uninitialized"
[cxx26]
mode = "vm-erroneous"
code = "E.vm.erroneous.uninitialized"
*/
#include <cstddef>
int main() {
  unsigned char x;
  auto b = static_cast<std::byte>(x);
  auto z = static_cast<unsigned char>(b);
  return z; // cf-fail
}
