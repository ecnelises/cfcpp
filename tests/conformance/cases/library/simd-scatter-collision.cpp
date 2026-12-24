/* cf-test
purpose = "Distinguish distinct scatter indices in one bucket and ignore unselected duplicates."
clauses = ["simd.permute.memory"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <simd>
namespace s = std::simd;
using V = s::vec<int, 4>;
constexpr int f() {
  int data[193]{};
  V i([](int index) { return index < 3 ? index * 64 : 64; });
  V x([](int j) { return 13 + j; });
  V::mask_type m(7u);
  s::partial_scatter_to(x, data, m, i);
  auto y = s::unchecked_gather_from(data, m, i);
  return y[3] == 0 ? s::reduce(y) : 1;
}
static_assert(f() == 42);
int main() { return f(); }
