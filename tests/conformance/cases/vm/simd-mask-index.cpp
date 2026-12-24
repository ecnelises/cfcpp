/* cf-test
purpose = "Enforce the lower bound of a scalar mask index."
clauses = ["simd.mask.subscr"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
years = [26]
*/
#include <simd>
namespace s = std::simd;
using V = s::vec<int, 4>;
using M = V::mask_type;
int main() {
  alignas(16) int data[8]{};
  V v(42);
  return M(true)[-1]; // cf-fail
  return 42;
}
