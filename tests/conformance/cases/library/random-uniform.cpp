/* cf-test
purpose = "Cover a full signed interval and override parameters for one call."
clauses = ["rand.dist.uni.int", "rand.req.dist"]
mode = "run"
result = 42
hosted = true
*/
#include <random>
struct Toggle {
  static constexpr unsigned long long min() { return 0; }
  static constexpr unsigned long long max() { return ~0ull; }
  unsigned long long x = 0;
  unsigned long long operator()() {
    auto old = x;
    x = ~x;
    return old;
  }
};
int main() {
  Toggle gen;
  using Dist = std::uniform_int_distribution<long long>;
  Dist dist(-9223372036854775807ll - 1, 9223372036854775807ll);
  if (dist(gen) != dist.min() || dist(gen) != dist.max())
    return 1;
  auto saved = dist.param();
  Dist::param_type single(17, 17);
  if (dist(gen, single) != 17 || saved != dist.param())
    return 2;
  dist.param(single);
  dist.reset();
  return dist.a() == 17 && dist.b() == 17 ? 42 : 3;
}
