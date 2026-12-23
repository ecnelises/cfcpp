/* cf-test
purpose = "Reject statically different lengths before using any vector elements."
clauses = ["linalg.helpers.mandates", "linalg.algs.blas1.dot"]
mode = "diagnose"
code = "E.static_assert"
years = [26]
*/
#include <linalg>
int a[2], b[3];
int main() {
  return std::linalg::dot(std::mdspan(a), std::mdspan(b)); // cf-fail
}
