/* cf-test
purpose = "A vector of dynamic permutation indices must stay within the input."
clauses = ["simd.permute.dynamic"]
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
  auto x = s::permute(v, V(4)); // cf-fail
  return 42;
}
