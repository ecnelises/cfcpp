/* cf-test
purpose = "Treat weights as masses even for unequal interval widths."
clauses = ["rand.dist.samp.pconst"]
mode = "run"
result = 42
hosted = true
*/
#include <random>
#include <cmath>
int main() {
  using Dist = std::piecewise_constant_distribution<>;
  Dist a({0., 2., 8.}, [](double x) { return x; });
  auto p = a.densities();
  if (a.min() != 0 || a.max() != 8 || p.size() != 2 ||
      std::abs(p[0] - 1.0 / 12) > 1e-15 ||
      std::abs(p[1] - 5.0 / 36) > 1e-15)
    return 1;
  Dist b(0, 4., 6., [](double x) { return x; });
  if (b.min() != 4 || b.max() != 6 || b.densities()[0] != 0.5)
    return 2;
  double cuts[] = {0, 1, 3, 4}, masses[] = {0, 1, 0};
  Dist::param_type only(cuts, cuts + 4, masses);
  std::minstd_rand gen;
  for (int i = 0; i < 8; ++i) {
    double x = a(gen, only);
    if (!(x >= 1 && x < 3))
      return 3;
  }
  auto cuts2 = a.intervals();
  return cuts2.size() == 3 && cuts2[1] == 2 ? 42 : 4;
}
