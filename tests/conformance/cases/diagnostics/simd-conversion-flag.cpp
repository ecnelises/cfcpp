/* cf-test
purpose = "A narrowing scalar memory transfer requires flag_convert."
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
  auto x = s::partial_load<s::vec<short, 4>>(data); // cf-fail
  return 42;
}
