/* cf-test
purpose = "Reject a bit ceiling that cannot be represented in the result type."
clauses = ["bit.pow.two"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
*/
#include <bit>
int main() {
  return std::bit_ceil(0x80000001u); // cf-fail
}
