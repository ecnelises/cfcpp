/* cf-test
purpose = "Stage vector output arguments for decompositions and for remainder quotients when input aliases output."
clauses = ["simd.math"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <simd>
namespace s = std::simd;
using V = s::vec<double, 3>;
using I = s::vec<int, 3>;
constexpr bool test() {
  V x([](int i) { return (i + 1) * 1.25; });
  I ex;
  V y = std::frexp(x, &ex);
  if (ex[0] != 1 || ex[1] != 2 || ex[2] != 2 || std::ldexp(y, ex)[2] != 3.75)
    return false;
  if (std::scalbn(y, ex)[0] != x[0] ||
      std::scalbln(y, s::vec<long, 3>(ex))[1] != x[1])
    return false;
  V frac = std::modf(x, &x);
  if (x[0] != 1 || x[2] != 3 || frac[1] != 0.5 || frac[2] != 0.75)
    return false;
  auto z = std::remquo(x, 1.5, &ex);
  if (z[0] != -0.5 || z[1] != 0.5 || z[2] != 0 || ex[2] != 2)
    return false;
  return std::remquo(6., x, &ex)[2] == 0 && ex[2] == 2;
}
static_assert(test());
int main() { return test() ? 42 : 1; }
