/* cf-test
purpose = "Preserve finite densities and draws across the binary64 range."
clauses = ["rand.dist.samp.pconst", "rand.dist.samp.plinear"]
mode = "run"
result = 42
hosted = true
*/
#include <random>
#include <cmath>
#include <limits>

int main() {
  double big = std::numeric_limits<double>::max();
  std::piecewise_constant_distribution<> a(
      {-big, big}, [](double x) { return x == 0 ? 1. : 0.; });
  std::piecewise_linear_distribution<> b(2, -big, big, [](double) { return 1.; });
  auto p = a.densities();
  auto q = b.densities();
  if (!(p[0] > 0) || p[0] != q[0] || p[0] != q[2] || b.intervals()[1] != 0)
    return 1;
  std::minstd_rand gen(58);
  for (int i = 0; i < 4; ++i)
    if (!std::isfinite(a(gen)) || !std::isfinite(b(gen)))
      return 2;
  return 42;
}
