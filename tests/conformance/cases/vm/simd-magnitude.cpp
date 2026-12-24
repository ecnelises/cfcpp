/* cf-test
purpose = "An unrepresentable signed lane magnitude violates the precondition."
clauses = ["simd.math"]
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
  auto x = std::abs(V(std::numeric_limits<int>::lowest())); // cf-fail
  return 42;
}
