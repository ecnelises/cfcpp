/* cf-test
purpose = "Reject a mismatched dynamic extent even with an empty product."
clauses = ["linalg.helpers.mandates", "linalg.algs.blas3.gemm"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
years = [26]
*/
#include <linalg>
int main() {
  int a[3], b[3], c[3];
  std::mdspan x(a, 0, 2);
  std::mdspan y(b, 3, 1);
  std::mdspan z(c, 0, 1);
  std::linalg::matrix_product(x, y, z); // cf-fail
}
