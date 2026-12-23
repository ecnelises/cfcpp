/* cf-test
purpose = "Require a compatible update matrix in a statically sized product."
clauses = ["linalg.algs.blas3.gemm"]
mode = "diagnose"
code = "E.static_assert"
years = [26]
*/
#include <linalg>
using namespace std;
int main() {
  int a[6], b[6], c[4];
  mdspan<int, extents<int, 2, 3>> m(a, 2, 3);
  mdspan<int, extents<int, 3, 2>> n(b, 3, 2);
  mdspan<int, extents<int, 2, 2>> o(c, 2, 2);
  linalg::matrix_product(m, n, m, o); // cf-fail
}
