/* cf-test
purpose = "Exercise both sides of the unit shape and derived positive distributions."
clauses = ["rand.dist.pois.gamma", "rand.dist.norm.chisq", "rand.dist.norm.f"]
mode = "run"
result = 42
hosted = true
*/
#include <random>
int main() {
  std::minstd_rand gen(23);
  std::gamma_distribution<> small(0.5, 3), large(7);
  std::chi_squared_distribution<> chi(4);
  std::fisher_f_distribution<> f(6, 10);
  if (small.alpha() != 0.5 || small.beta() != 3 || large.beta() != 1)
    return 1;
  if (chi.n() != 4 || f.m() != 6 || f.n() != 10)
    return 2;
  return small(gen) >= 0 && large(gen) >= 0 && chi(gen) >= 0 && f(gen) >= 0 ? 42 : 3;
}
