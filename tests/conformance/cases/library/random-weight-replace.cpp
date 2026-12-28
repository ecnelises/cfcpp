/* cf-test
purpose = "Replace weighted distribution tables of different sizes and preserve state and formatting on throwing extraction."
clauses = ["rand.req.dist", "rand.dist.samp.discrete", "rand.dist.samp.pconst"]
hosted = true
mode = "run"
result = 42
*/
#include <random>
#include <sstream>
template <class D> bool replace(D value, const D &desired) {
  std::stringstream io;
  io << desired;
  io >> value;
  if (io.fail() || value.param() != desired.param())
    return false;
  std::istringstream empty("  ");
  empty.setf(std::ios_base::hex, std::ios_base::basefield);
  auto flags = empty.flags();
  empty.exceptions(std::ios_base::failbit);
  try {
    empty >> value;
    return false;
  } catch (const std::ios_base::failure &) {
    return empty.flags() == flags && value.param() == desired.param();
  }
}
int main() {
  std::discrete_distribution<unsigned> large{1., 2., 3., 4., 5., 6.};
  if (!replace(large, std::discrete_distribution<unsigned>{0., 1.}))
    return 1;
  double bounds[] = {-4., -2., 3., 7.};
  double masses[] = {2., 5., 4.};
  std::piecewise_constant_distribution<> pieces(bounds, bounds + 4, masses);
  if (!replace(std::piecewise_constant_distribution<>{}, pieces))
    return 2;
  return 42;
}
