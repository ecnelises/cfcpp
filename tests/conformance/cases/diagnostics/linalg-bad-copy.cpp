/* cf-test
purpose = "Reject a copy between statically incompatible matrix shapes."
clauses = ["linalg.helpers.mandates", "linalg.algs.blas1.copy"]
mode = "diagnose"
code = "E.static_assert"
years = [26]
*/
#include <linalg>
using E = std::extents<int, 2, 3>;
using F = std::extents<int, 3, 2>;
int main() {
  int a[6]{}, b[6]{};
  std::mdspan<int, E> x(a);
  std::mdspan<int, F> y(b);
  std::linalg::copy(x, y); // cf-fail
}
