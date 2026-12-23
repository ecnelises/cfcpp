/* cf-test
purpose = "Rescale extreme normal and subnormal operands before squaring."
clauses = ["linalg.algs.blas1.nrm2"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <limits>
#include <linalg>
namespace la = std::linalg;
int main() {
  double tiny = std::numeric_limits<double>::denorm_min();
  double x[] = {3 * tiny, 4 * tiny};
  auto v = std::mdspan(x);
  if (la::vector_two_norm(v) != 5 * tiny)
    return 1;
  x[0] = 0x1.8p+1022;
  x[1] = 0x1p+1023;
  if (la::vector_two_norm(v) != 0x1.4p+1023)
    return 2;
  x[0] = x[1] = std::numeric_limits<double>::infinity();
  if (!std::isinf(la::vector_two_norm(v)))
    return 3;
  x[0] = std::numeric_limits<double>::quiet_NaN();
  if (!std::isnan(la::vector_two_norm(v)))
    return 4;
  float y[] = {0x1p+127f, 0x1p+127f};
  auto vec = std::mdspan(y);
  if (la::vector_two_norm(vec, 0.) != std::sqrt(2.) * 0x1p+127)
    return 5;
  return 42;
}
