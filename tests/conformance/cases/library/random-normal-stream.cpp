/* cf-test
purpose = "Restore a normal distribution after an odd number of draws."
clauses = ["rand.dist.norm.normal", "rand.req.dist"]
mode = "run"
result = 42
hosted = true
*/
#include <random>
#include <sstream>
int main() {
  std::minstd_rand gen(12);
  std::normal_distribution<> a(2, 3), b;
  a(gen);
  auto other = gen;
  std::stringstream stream;
  stream << a;
  stream >> b;
  if (stream.fail() || a.param() != b.param())
    return 1;
  for (int i = 0; i < 4; ++i)
    if (a(gen) != b(other))
      return 2;
  return other == gen ? 42 : 3;
}
