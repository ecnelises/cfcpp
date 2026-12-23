/* cf-test
purpose = "Normalize large discrete weights and skip zero probabilities."
clauses = ["rand.dist.samp.discrete"]
mode = "run"
result = 42
hosted = true
*/
#include <random>
struct Zero {
  using result_type = unsigned;
  static constexpr unsigned min() { return 0; }
  static constexpr unsigned max() { return 65535; }
  unsigned operator()() { return 0; }
};
int main() {
  using Dist = std::discrete_distribution<short>;
  Dist a{0, 1e308, 0, 1e308};
  auto p = a.probabilities();
  if (p.size() != 4 || p[1] != 0.5 || p[3] != 0.5 || a.max() != 3)
    return 1;
  Zero zero;
  if (a(zero) != 1)
    return 2;
  std::minstd_rand gen;
  Dist b(2, 0., 4., [](double x) { return x; });
  auto q = b.probabilities();
  if (q[0] != 0.25 || q[1] != 0.75)
    return 3;
  Dist::param_type point{0, 0, 5};
  if (a(gen, point) != 2 || a.max() != 3)
    return 4;
  Dist empty;
  return empty(gen) == 0 && empty.probabilities()[0] == 1 ? 42 : 5;
}
