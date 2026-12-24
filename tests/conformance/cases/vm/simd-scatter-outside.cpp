/* cf-test
purpose = "Partial scatter still requires distinct selected indices when both are out of bounds."
clauses = ["simd.permute.memory"]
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
  s::partial_scatter_to(v, data, V(11)); // cf-fail
  return 42;
}
