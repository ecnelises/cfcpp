/* cf-test
purpose = "Do not read past the range in an unchecked gather."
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
  auto x = s::unchecked_gather_from(data, V(8)); // cf-fail
  return 42;
}
