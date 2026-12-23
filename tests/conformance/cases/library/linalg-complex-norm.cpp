/* cf-test
purpose = "Account for both components of complex elements and handle empty matrix dimensions."
clauses = ["linalg.algs.blas1.matfrobnorm", "linalg.algs.blas1.matonenorm", "linalg.algs.blas1.matinfnorm", "linalg.algs.blas1.iamax", "linalg.algs.blas1.nrm2"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <complex>
#include <execution>
#include <linalg>
namespace la = std::linalg;
int main() {
  using C = std::complex<double>;
  C v[] = {{6, 0}, {-4, 3}, {0, -7}, {3, 4}};
  auto a = std::mdspan(v);
  if (la::vector_idx_abs_max(a) != 1)
    return 1;
  if (la::vector_two_norm(std::execution::unseq, a) != std::sqrt(135.))
    return 2;
  std::mdspan<C, std::extents<int, 0, 4>> empty(v);
  if (la::matrix_frob_norm(empty, C(-3, 4)) != C(5, 0))
    return 3;
  if (la::matrix_inf_norm(empty, 42.) != 42 ||
      la::matrix_one_norm(empty, 42.) != 42)
    return 4;
  return 42;
}
