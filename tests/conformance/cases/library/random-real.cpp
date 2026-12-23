/* cf-test
purpose = "Keep the upper endpoint excluded when scaling rounds upward."
clauses = ["rand.dist.uni.real", "rand.util.canonical", "rand.dist.bern.bernoulli"]
mode = "run"
result = 42
hosted = true
*/
#include <random>
struct High {
  static constexpr unsigned long long min() { return 0; }
  static constexpr unsigned long long max() { return ~0ull; }
  unsigned long long operator()() { return max(); }
};
int main() {
  High gen;
  std::uniform_real_distribution<double> d(1.0, 2.0);
  double x = d(gen);
  if (!(x >= 1 && x < 2))
    return 1;
  std::uniform_real_distribution<float> f(-2.0f, -1.0f);
  float y = f(gen);
  if (!(y >= -2 && y < -1))
    return 2;
  std::bernoulli_distribution coin(1);
  return coin(gen) && !coin(gen, std::bernoulli_distribution::param_type(0)) ? 42 : 3;
}
