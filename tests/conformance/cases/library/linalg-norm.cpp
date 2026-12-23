/* cf-test
purpose = "Compute norms with an initial value and choose the first maximum in a tie."
clauses = ["linalg.algs.blas1.asum", "linalg.algs.blas1.iamax", "linalg.algs.blas1.nrm2"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <execution>
#include <linalg>
using namespace std::linalg;
int main() {
  double x[] = {-3, 4};
  auto v = std::mdspan(x);
  using std::execution::seq;
  if (vector_two_norm(v) != 5 || vector_two_norm(seq, v, -12.) != 13)
    return 1;
  if (vector_abs_sum(v) != 7 || vector_abs_sum(seq, v, 35.) != 42)
    return 2;
  if (vector_idx_abs_max(v) != 1)
    return 3;
  x[0] = -4;
  if (vector_idx_abs_max(seq, v) != 0)
    return 4;
  std::mdspan<double, std::dims<1, int>> empty(x, 0);
  if (vector_idx_abs_max(empty) != std::numeric_limits<unsigned>::max() ||
      vector_two_norm(empty, -42.) != 42)
    return 5;
  return 42;
}
