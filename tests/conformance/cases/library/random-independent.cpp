/* cf-test
purpose = "Combine uneven bit groups and handle rejection and a full-width generator."
clauses = ["rand.adapt.ibits", "rand.req.adapt"]
mode = "run"
result = 42
hosted = true
*/
#include <random>
using Small = std::linear_congruential_engine<unsigned, 1, 1, 13>;
int main() {
  std::independent_bits_engine<std::minstd_rand, 64, unsigned long long> a;
  std::independent_bits_engine<std::mt19937_64, 64, unsigned long long> b;
  Small source;
  std::independent_bits_engine<Small, 11, unsigned> c(source);
  if (a() != 424588054300794693ull || b() != 14514284786278117030ull)
    return 1;
  if (c.max() != 2047 || c() != 1253 || c() != 1473)
    return 2;
  c.seed();
  return c.base() == source ? 42 : 3;
}
