/* cf-test
purpose = "An over-aligned load must respect the supplied alignment."
clauses = ["simd.loadstore"]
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
  auto x = s::partial_load<V>(data + 1, 4, s::flag_overaligned<16>); // cf-fail
  return 42;
}
