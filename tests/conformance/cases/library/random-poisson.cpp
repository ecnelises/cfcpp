/* cf-test
purpose = "Draw from both count generation regimes and retain the original mean."
clauses = ["rand.dist.pois.poisson"]
mode = "run"
result = 42
hosted = true
*/
#include <random>
int main() {
  std::minstd_rand gen(5050);
  using Dist = std::poisson_distribution<int>;
  Dist dist(3);
  if (dist(gen) < 0 || dist(gen, Dist::param_type(10000)) < 0)
    return 1;
  dist.reset();
  return dist.mean() == 3 && dist.min() == 0 ? 42 : 2;
}
