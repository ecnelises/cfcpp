/* cf-test
purpose = "Normalize trapezoids and skip flat zero intervals."
clauses = ["rand.dist.samp.plinear"]
mode = "run"
result = 42
hosted = true
*/
#include <random>
int main() {
  using Dist = std::piecewise_linear_distribution<float>;
  Dist ramp(2, 0.f, 4.f, [](float x) { return x; });
  auto p = ramp.densities();
  if (p.size() != 3 || p[0] != 0 || p[1] != 0.25 || p[2] != 0.5)
    return 1;
  Dist a({42.f}, [](float) { return 0.f; });
  if (a.param() != Dist().param() || a.min() != 0 || a.max() != 1)
    return 2;
  float cuts[] = {-4, 0, 1, 4}, heights[] = {0, 0, 1, 0};
  a.param(Dist::param_type(cuts, cuts + 4, heights));
  auto h = a.densities();
  if (h.size() != 4 || h[2] != 0.5)
    return 3;
  std::minstd_rand gen(11);
  for (int i = 0; i < 16; ++i) {
    float x = a(gen);
    if (!(x >= 0 && x < 4))
      return 4;
  }
  return 42;
}
