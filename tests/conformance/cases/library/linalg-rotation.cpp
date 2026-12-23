/* cf-test
purpose = "Generate and apply a real plane rotation including a subnormal input pair."
clauses = ["linalg.algs.blas1.givens.lartg", "linalg.algs.blas1.givens.rot"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <execution>
#include <linalg>
using namespace std::linalg;
int main() {
  double x[] = {-3, 6}, y[] = {4, -8};
  auto [c, s, r] = setup_givens_rotation(x[0], y[0]);
  apply_givens_rotation(std::execution::unseq, std::mdspan(x), std::mdspan(y),
                        c, s);
  if (r != 5 || std::abs(x[0] - 5.) > 1e-14 || std::abs(x[1] + 10.) > 1e-14 ||
      std::abs(y[0]) > 1e-14 || std::abs(y[1]) > 1e-14)
    return 1;
  auto zero = setup_givens_rotation(0.f, 0.f);
  auto tiny = std::numeric_limits<double>::denorm_min();
  auto small = setup_givens_rotation(3 * tiny, 4 * tiny);
  if (zero.c != 1 || zero.r != 0 || small.r != 5 * tiny || small.c != 0.6 ||
      small.s != 0.8)
    return 2;
  return 42;
}
