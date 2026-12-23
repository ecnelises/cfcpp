/* cf-test
purpose = "Use substitution in dependency order for both explicit and implicit pivots."
clauses = ["linalg.algs.blas2.trsv", "linalg.algs.blas2.trmv"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <linalg>
using namespace std;
using namespace std::linalg;
int main() {
  int a[]{2, 99, 99, -1, 3, 99, 4, -1, 4}, x[]{1, 2, -3}, y[]{4, 8, 9};
  mdspan<int, extents<int, 3, 3>> m(a, 3, 3);
  mdspan v(x);
  mdspan w(y);
  triangular_matrix_vector_product(m, lower_triangle, explicit_diagonal, v, w);
  if (w[0] != 2 || w[1] != 5 || w[2] != -10)
    return 1;
  triangular_matrix_vector_solve(m, lower_triangle, explicit_diagonal, w);
  if (w[0] != 1 || w[1] != 2 || w[2] != -3)
    return 2;
  triangular_matrix_vector_product(execution::unseq, transposed(m),
                                   upper_triangle, implicit_unit_diagonal, w);
  if (w[0] != -13 || w[1] != 5 || w[2] != -3)
    return 3;
  triangular_matrix_vector_solve(execution::seq, transposed(m), upper_triangle,
                                 implicit_unit_diagonal, w, v);
  return v[0] == 1 && v[1] == 2 && v[2] == -3 ? 42 : 4;
}
