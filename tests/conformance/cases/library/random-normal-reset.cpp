/* cf-test
purpose = "Reset saved state without changing parameters."
clauses = ["rand.dist.norm.normal", "rand.dist.norm.lognormal"]
mode = "run"
result = 42
hosted = true
*/
#include <random>
int main() {
  using Dist = std::normal_distribution<float>;
  std::minstd_rand gen(42);
  Dist dist(2, 3);
  dist(gen);
  dist.reset();
  auto other = gen;
  Dist fresh(dist.param());
  if (dist(gen) != fresh(other) || gen != other)
    return 1;
  Dist::param_type replacement(7, 2);
  dist(gen, replacement);
  if (dist.mean() != 2 || dist.stddev() != 3)
    return 2;
  std::lognormal_distribution<> lognormal;
  return lognormal.m() == 0 && lognormal.s() == 1 && lognormal(gen) > 0 ? 42 : 3;
}
