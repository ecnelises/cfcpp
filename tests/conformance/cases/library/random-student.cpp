/* cf-test
purpose = "Generate real samples on both sides of zero with unbounded support."
clauses = ["rand.dist.norm.t", "rand.dist.norm.cauchy"]
mode = "run"
result = 42
hosted = true
*/
#include <random>
#include <cmath>
int main() {
  std::minstd_rand gen;
  std::student_t_distribution<> t(5);
  std::cauchy_distribution<> cauchy(-2, 3);
  if (t.n() != 5 || cauchy.a() != -2 || cauchy.b() != 3)
    return 1;
  return t.min() < 0 && cauchy.max() > 0 &&
         std::isfinite(t(gen)) && std::isfinite(cauchy(gen)) ? 42 : 2;
}
