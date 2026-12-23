/* cf-test
purpose = "Round-trip weighted state and reject incomplete or invalid weights."
clauses = ["rand.dist.samp.discrete", "rand.dist.samp.plinear", "rand.req.dist"]
mode = "run"
result = 42
hosted = true
*/
#include <random>
#include <sstream>
template <class D> bool check(D a, const char *bad) {
  D b;
  std::stringstream stream;
  stream << a;
  stream >> b;
  if (stream.fail() || a.param() != b.param())
    return false;
  std::istringstream invalid(bad);
  invalid >> b;
  if (!invalid.fail() || a.param() != b.param())
    return false;
  std::minstd_rand left(42), right(42);
  for (int i = 0; i < 2; ++i)
    if (a(left) != b(right))
      return false;
  return left == right;
}
int main() {
  std::discrete_distribution<> choices{0, 3, 0.125, 5};
  std::piecewise_linear_distribution<> curve({1., 2., 3.5}, [](double x) { return x; });
  if (!check(choices, "3 0 0 0") || !check(choices, "4 1 2"))
    return 1;
  if (!check(curve, "2 7 6 1 1") || !check(curve, "3 0 1 2 3 4 -1"))
    return 2;
  return 42;
}
