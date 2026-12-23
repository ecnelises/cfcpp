/* cf-test
purpose = "Distinguish the sum of component magnitudes from complex matrix norms."
clauses = ["linalg.algs.blas1.asum", "linalg.algs.blas1.matfrobnorm", "linalg.algs.blas1.matonenorm", "linalg.algs.blas1.matinfnorm"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <complex>
#include <linalg>
using namespace std::linalg;
int main() {
  using C = std::complex<double>;
  C x[] = {{-3, 4}, {-5, 12}, {0, 8}, {9, 0}};
  auto z = std::mdspan(x);
  if (vector_abs_sum(z) != C(41, 0) || vector_abs_sum(z, 1.) != 42)
    return 1;
  auto m = std::mdspan(x, 2, 2);
  if (matrix_one_norm(m) != 22 || matrix_inf_norm(m) != 18)
    return 2;
  if (matrix_one_norm(m, 20.) != 42 || matrix_inf_norm(m, 24.) != 42)
    return 3;
  if (matrix_frob_norm(m) != std::sqrt(339.))
    return 4;
  return 42;
}
