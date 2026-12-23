/* cf-test
purpose = "Multiply a packed symmetric matrix on either side of a rectangular view."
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
  int a[]{1, 2, 3, 4, -1, 1}, b[]{2, 3, 4}, c[6]{};
  mdspan m(a, 3, 2);
  using P = layout_blas_packed<lower_triangle_t, row_major_t>;
  mdspan<int, extents<int, 2, 2>, P> n(b, 2, 2);
  mdspan o(c, 3, 2);
  symmetric_matrix_product(m, n, lower_triangle, o);
  if (o[0, 0] != 8 || o[0, 1] != 11 || o[1, 0] != 18 || o[1, 1] != 25 ||
      o[2, 0] != 1 || o[2, 1] != 1)
    return 1;
  auto r = transposed(o);
  symmetric_matrix_product(execution::unseq, n, lower_triangle, transposed(m),
                           r, r);
  if (o[1, 1] != 50 || o[2, 0] != 2)
    return 2;
  symmetric_matrix_product(execution::par, m, n, lower_triangle, scaled(-1, o),
                           o);
  return o[0, 0] == -8 && o[1, 0] == -18 && o[2, 1] == -1 ? 42 : 3;
}
