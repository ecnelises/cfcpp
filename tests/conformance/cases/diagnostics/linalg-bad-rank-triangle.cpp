/* cf-test
purpose = "Match the packed addend to the requested output triangle."
clauses = ["linalg.algs.blas2.rank2"]
mode = "diagnose"
code = "E.static_assert"
years = [26]
*/
#include <linalg>
using namespace std;
using namespace std::linalg;
int main() {
  int a[3], b[2], c[4];
  using P = layout_blas_packed<lower_triangle_t, row_major_t>;
  mdspan<int, extents<int, 2, 2>, P> m(a, 2, 2);
  mdspan x(b);
  mdspan o(c, 2, 2);
  symmetric_matrix_rank_2_update(x, x, m, o, upper_triangle); // cf-fail
}
