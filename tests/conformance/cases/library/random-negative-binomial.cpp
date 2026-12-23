/* cf-test
purpose = "Check a certain success and geometric and negative binomial samples."
clauses = ["rand.dist.bern.negbin", "rand.dist.bern.geo"]
mode = "run"
result = 42
hosted = true
*/
#include <random>
int main() {
  std::minstd_rand gen;
  std::negative_binomial_distribution<> dist(4, 1);
  if (dist(gen) != 0 || dist.k() != 4 || dist.p() != 1)
    return 1;
  dist.param(std::negative_binomial_distribution<>::param_type(7, 0.25));
  std::geometric_distribution<> geom;
  return dist(gen) >= 0 && geom.p() == 0.5 && geom(gen) >= 0 ? 42 : 2;
}
