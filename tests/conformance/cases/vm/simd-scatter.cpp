/* cf-test
purpose = "Selected scatter indices must be distinct."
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
  s::unchecked_scatter_to(v, data, V(1)); // cf-fail
  return 42;
}
