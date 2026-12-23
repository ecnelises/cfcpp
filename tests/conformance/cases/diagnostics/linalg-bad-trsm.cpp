/* cf-test
purpose = "Check the right-hand side dimension for a right triangular solve."
clauses = ["linalg.algs.blas3.inplacetrsm"]
mode = "diagnose"
code = "E.static_assert"
years = [26]
*/
#include <linalg>
using namespace std;
using namespace std::linalg;
int main() {
  int a[4], x[6];
  mdspan<int, extents<int, 2, 2>> m(a, 2, 2);
  mdspan<int, extents<int, 2, 3>> b(x, 2, 3);
  auto t = upper_triangle;
  triangular_matrix_matrix_right_solve(m, t, explicit_diagonal, b); // cf-fail
}
