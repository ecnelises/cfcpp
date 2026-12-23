/* cf-test
purpose = "An integral vector does not meet the floating-point norm mandate."
clauses = ["linalg.algs.blas1.nrm2"]
mode = "diagnose"
code = "E.static_assert"
years = [26]
*/
#include <linalg>
int main() {
  int a[] = {3, 4};
  return std::linalg::vector_two_norm(std::mdspan(a)); // cf-fail
}
