/* cf-test
purpose = "Diagnose insufficient static extent for an unchecked load."
clauses = ["simd.loadstore"]
mode = "diagnose"
code = "E.static_assert"
years = [26]
*/
#include <simd>
namespace s = std::simd;
using V = s::vec<int, 4>;
using M = V::mask_type;
int main() {
  alignas(16) int data[8]{};
  V v(42);
  int small[2]{};
  auto x = s::unchecked_load<V>(small); // cf-fail
  return 42;
}
