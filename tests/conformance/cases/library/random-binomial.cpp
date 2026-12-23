/* cf-test
purpose = "Handle both endpoints and an override in the large-trial path."
clauses = ["rand.dist.bern.bin"]
mode = "run"
result = 42
hosted = true
*/
#include <random>
int main() {
  std::minstd_rand gen;
  using Dist = std::binomial_distribution<long long>;
  Dist dist(42, 1);
  if (dist(gen) != 42 || dist.min() != 0 || dist.max() != 42)
    return 1;
  if (dist(gen, Dist::param_type(110, 0)) != 0)
    return 2;
  auto value = dist(gen, Dist::param_type(100000, 0.25));
  return value >= 0 && value <= 100000 && dist.t() == 42 && dist.p() == 1 ? 42 : 3;
}
