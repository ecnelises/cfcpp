/* cf-test
purpose = "Apply a unitary rotation and preserve phase for unequal complex inputs."
clauses = ["linalg.algs.blas1.givens.lartg", "linalg.algs.blas1.givens.rot"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <complex>
#include <linalg>
using namespace std;
using namespace std::linalg;
int main() {
  using C = complex<double>;
  C x[] = {C(3, 4)}, y[] = {C(0, 12)};
  auto [c, s, r] = setup_givens_rotation(x[0], y[0]);
  if (std::abs(c * c + norm(s) - 1) > 1e-14 ||
      std::abs(std::abs(r) - 13) > 1e-13)
    return 1;
  apply_givens_rotation(mdspan(x), mdspan(y), c, s);
  if (std::abs(x[0] - r) > 1e-13 || std::abs(y[0]) > 1e-13)
    return 2;
  auto q = setup_givens_rotation(C(0), C(-3, 4));
  if (q.c != 0 || q.r != C(5) || std::abs(q.s - C(-0.6, -0.8)) > 1e-14)
    return 3;
  auto d = setup_givens_rotation(C(1e-290, -1e-290), C(1e290, 1e290));
  return std::abs(d.s - C(0, -1)) < 1e-14 &&
                 std::abs(std::abs(d.r) / 1e290 - std::sqrt(2.)) < 1e-14
             ? 42
             : 4;
}
