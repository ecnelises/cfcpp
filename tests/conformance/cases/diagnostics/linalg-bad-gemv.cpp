/* cf-test
purpose = "Reject incompatible contracted dimensions of a matrix-vector product."
clauses = ["linalg.algs.blas2.gemv"]
mode = "diagnose"
code = "E.static_assert"
years = [26]
*/
#include <linalg>
using namespace std;
using namespace std::linalg;
int main() {
  int a[6], x[2], y[2];
  mdspan<int, extents<int, 2, 3>> m(a, 2, 3);
  matrix_vector_product(m, mdspan(x), mdspan(y)); // cf-fail
}
