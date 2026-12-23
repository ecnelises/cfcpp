/* cf-test
purpose = "Require a square triangular coefficient matrix."
clauses = ["linalg.algs.blas2.trsv"]
mode = "diagnose"
code = "E.static_assert"
years = [26]
*/
#include <linalg>
using namespace std;
using namespace std::linalg;
int main() {
  int a[6], x[2];
  mdspan<int, extents<int, 2, 3>> m(a, 2, 3);
  auto t = upper_triangle;
  mdspan v(x);
  triangular_matrix_vector_solve(m, t, explicit_diagonal, v); // cf-fail
}
