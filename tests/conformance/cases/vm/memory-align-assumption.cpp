/* cf-test
purpose = "Catch an incorrect stronger alignment promise."
clauses = ["ptr.align"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
*/
#include <memory>
int main() {
  alignas(16) int a[2]{};
  return *std::assume_aligned<16>(a + 1); // cf-fail
}
