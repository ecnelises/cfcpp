/* cf-test
purpose = "Enforce the upper bound of a scalar vector index."
clauses = ["simd.subscr"]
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
  return v[4]; // cf-fail
  return 42;
}
