/* cf-test
purpose = "A bit cast into an unsigned char preserves unknown bits."
clauses = ["basic.indet", "bit.cast"]
mode = "vm-ub"
code = "E.vm.ub.uninitialized"
[cxx26]
mode = "vm-erroneous"
code = "E.vm.erroneous.uninitialized"
*/
#include <bit>
int main() {
  signed char b;
  auto y = std::bit_cast<unsigned char>(b);
  return y; // cf-fail
}
