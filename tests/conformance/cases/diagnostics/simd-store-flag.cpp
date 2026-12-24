/* cf-test
purpose = "A narrowing store also requires explicit conversion."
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
  short dest[4]{};
  s::partial_store(v, dest); // cf-fail
  return 42;
}
