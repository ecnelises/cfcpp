/* cf-test
purpose = "Observe rate, shape and scale parameters of continuous distributions."
clauses = ["rand.dist.pois.exp", "rand.dist.pois.weibull", "rand.dist.pois.extreme"]
mode = "run"
result = 42
hosted = true
*/
#include <random>
#include <cmath>
int main() {
  std::minstd_rand gen;
  std::exponential_distribution<> exp(3);
  std::weibull_distribution<> weibull(2, 7);
  std::extreme_value_distribution<> extreme(-3, 2);
  if (exp.lambda() != 3 || weibull.a() != 2 || weibull.b() != 7)
    return 1;
  if (extreme.a() != -3 || extreme.b() != 2 || extreme.min() >= 0)
    return 2;
  return exp(gen) >= 0 && weibull(gen) >= 0 && std::isfinite(extreme(gen)) ? 42 : 3;
}
