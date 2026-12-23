/* cf-test
purpose = "Handle empty contracted dimensions and zero-order triangular systems."
clauses = ["linalg.algs.blas2.gemv", "linalg.algs.blas2.trsv"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <linalg>
using namespace std;
using namespace std::linalg;
int main() {
  int a[]{77}, x[]{4, 5}, y[]{12, -13};
  mdspan m(a, 2, 0);
  mdspan v(x, 0);
  mdspan w(y);
  matrix_vector_product(m, v, scaled(-2, w), w);
  if (w[0] != -24 || w[1] != 26)
    return 1;
  matrix_vector_product(m, v, w);
  auto empty = mdspan(a, 0, 0);
  triangular_matrix_vector_product(empty, lower_triangle, explicit_diagonal, v);
  triangular_matrix_vector_solve(empty, upper_triangle, explicit_diagonal, v);
  return w[0] == 0 && w[1] == 0 && x[0] == 4 && a[0] == 77 ? 42 : 2;
}
