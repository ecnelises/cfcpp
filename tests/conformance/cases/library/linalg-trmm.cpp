/* cf-test
purpose = "Assign triangular matrix products with both diagonal modes and an aliased addend."
clauses = ["linalg.algs.blas3.xxmm"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <linalg>
using namespace std;
using namespace std::linalg;
int main() {
  int a[]{1, 2, 3, 4, -1, 1}, b[]{2, 3, 9, 4}, c[6]{};
  mdspan m(a, 3, 2);
  mdspan n(b, 2, 2);
  mdspan o(c, 3, 2);
  triangular_matrix_product(m, n, upper_triangle, implicit_unit_diagonal, o);
  if (o[0, 0] != 1 || o[0, 1] != 5 || o[1, 0] != 3 || o[1, 1] != 13 ||
      o[2, 0] != -1 || o[2, 1] != -2)
    return 1;
  auto r = transposed(o);
  triangular_matrix_product(execution::seq, transposed(n), lower_triangle,
                            explicit_diagonal, transposed(m), r, r);
  if (o[0, 0] != 3 || o[0, 1] != 16 || o[1, 0] != 9 || o[1, 1] != 38 ||
      o[2, 0] != -3 || o[2, 1] != -1)
    return 2;
  triangular_matrix_product(execution::par, m, n, upper_triangle,
                            implicit_unit_diagonal, scaled(-1, o), o);
  return o[0, 0] == -2 && o[1, 0] == -6 && o[1, 1] == -25 && o[2, 1] == -1 ? 42
                                                                           : 3;
}
