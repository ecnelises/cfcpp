/* cf-test
purpose = "Match the triangle tag to packed storage before accessing entries."
clauses = ["linalg.algs.blas2.symv"]
mode = "diagnose"
code = "E.static_assert"
years = [26]
*/
#include <linalg>
using namespace std;
using namespace std::linalg;
int main() {
  int a[3], x[2], y[2];
  using P = layout_blas_packed<lower_triangle_t, column_major_t>;
  mdspan<int, extents<int, 2, 2>, P> m(a, 2, 2);
  auto t = upper_triangle;
  mdspan v(x);
  symmetric_matrix_vector_product(m, t, v, mdspan(y)); // cf-fail
}
