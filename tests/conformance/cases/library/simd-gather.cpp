/* cf-test
purpose = "Check masked gathers and scatters on signed indices and partial transfers across a boundary."
clauses = ["simd.permute.memory", "simd.flags.overview"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <simd>
namespace s = std::simd;
constexpr bool test() {
  short a[5] = {1, 22, 3, 4, 20};
  int b[4] = {4, 1, -3, 17};
  s::basic_vec idx(b);
  auto k = idx < 5 && idx >= 0;
  auto x = s::partial_gather_from(a, idx);
  if (x.size() != 4 || x[2] != 0 || x[3] != 0 || x[0] + x[1] != 42)
    return false;
  auto y = s::unchecked_gather_from<s::vec<double, 4>>(a, k, idx);
  if (y[0] != 20 || y[1] != 22 || y[2] != 0 || y[3] != 0)
    return false;
  int r[5] = {};
  s::partial_scatter_to(x, r, idx);
  if (r[1] != 22 || r[4] != 20)
    return false;
  s::unchecked_scatter_to(y * 2., r, k, idx, s::flag_convert);
  return r[1] == 44 && r[4] == 40 && r[0] == 0;
}
static_assert(test());
int main() { return test() ? 42 : 1; }
