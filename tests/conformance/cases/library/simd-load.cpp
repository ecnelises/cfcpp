/* cf-test
purpose = "Load and store ranges, counted iterators and sentinel pairs with masks and combined flags."
clauses = ["simd.loadstore", "simd.flags.oper"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <simd>
namespace s = std::simd;
using V = s::vec<int, 4>;
using M = V::mask_type;
constexpr bool test() {
  alignas(16) short a[6] = {1, 2, 3, 4, 5, 6};
  auto b = s::unchecked_load<V>(a, s::flag_aligned | s::flag_overaligned<16>);
  if (b[3] != 4)
    return false;
  auto c = s::partial_load<V>(a + 3, 3, M(13u));
  if (c[2] != 6 || c[3] || c[1])
    return false;
  auto d = s::partial_load<V>(a + 4, a + 6);
  if (d[1] != 6 || d[2])
    return false;
  int x[4] = {-1, -1, -1, -1};
  s::unchecked_store(b, x, M(5u));
  if (x[0] != 1 || x[1] != -1 || x[2] != 3 || x[3] != -1)
    return false;
  s::partial_store(c, x + 1, 1);
  if (x[1] != 4 || x[2] != 3)
    return false;
  s::partial_store(d, x + 2, x + 4, M(true));
  if (x[2] != 5 || x[3] != 6)
    return false;
  s::unchecked_store(c, a, s::flag_convert);
  return a[0] == 4 && a[2] == 6;
}
static_assert(test());
int main() { return test() ? 42 : 1; }
