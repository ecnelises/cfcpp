/* cf-test
purpose = "Check both column counts before a symmetric rank-2k update."
clauses = ["linalg.algs.blas3.rank2k"]
mode = "diagnose"
code = "E.static_assert"
years = [26]
*/
#include <linalg>
using namespace std;
int main() {
  int a[6], b[6], c[4];
  mdspan<int, extents<int, 2, 3>> m(a, 2, 3);
  mdspan<int, extents<int, 2, 2>> n(b, 2, 2), o(c, 2, 2);
  auto t = linalg::upper_triangle;
  linalg::symmetric_matrix_rank_2k_update(m, n, o, t); // cf-fail
}
