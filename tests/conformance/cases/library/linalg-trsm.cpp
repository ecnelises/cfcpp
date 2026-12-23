/* cf-test
purpose = "Use packed triangular systems with multiple rows or columns of right-hand sides."
clauses = ["linalg.algs.blas3.trsm", "linalg.algs.blas3.trmm", "linalg.algs.blas3.inplacetrsm"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <linalg>
using namespace std;
using namespace std::linalg;
int main() {
  int a[]{2, -2, 4, 1, 3, 4}, x[]{1, 2, -3, 4, 2, 1}, y[6]{};
  using P = layout_blas_packed<lower_triangle_t, row_major_t>;
  mdspan<int, extents<int, 3, 3>, P> m(a, 3, 3);
  mdspan v(x, 2, 3);
  mdspan w(y, 2, 3);
  triangular_matrix_right_product(m, lower_triangle, explicit_diagonal, v);
  if (v[0, 0] != -5 || v[0, 1] != -1 || v[0, 2] != -12)
    return 1;
  triangular_matrix_matrix_right_solve(execution::par, m, lower_triangle,
                                       explicit_diagonal, v, w);
  if (w[0, 0] != 1 || w[0, 1] != 2 || w[0, 2] != -3 || w[1, 0] != 4 ||
      w[1, 1] != 2 || w[1, 2] != 1)
    return 2;
  auto r = transposed(w);
  triangular_matrix_left_product(execution::unseq, m, lower_triangle,
                                 implicit_unit_diagonal, r);
  if (r[0, 0] != 1 || r[1, 0] != 0 || r[2, 0] != 4)
    return 3;
  triangular_matrix_matrix_left_solve(m, lower_triangle, implicit_unit_diagonal,
                                      r);
  return r[0, 0] == 1 && r[1, 0] == 2 && r[2, 0] == -3 && r[2, 1] == 1 ? 42 : 4;
}
