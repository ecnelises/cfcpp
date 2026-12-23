/* cf-test
purpose = "Use Hermitian reflection and real diagonal parts on both sides of a product."
clauses = ["linalg.algs.blas3.xxmm"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <complex>
#include <linalg>
using namespace std;
using namespace std::linalg;
int main() {
  using C = complex<double>;
  C a[]{{1, 2}, {-1, 3}}, b[]{{2, 3}, {0, 1}, {99, 87}, {4, 5}}, c[2]{};
  mdspan m(a, 2, 1);
  mdspan n(b, 2, 2);
  mdspan o(c, 2, 1);
  hermitian_matrix_product(execution::seq, n, upper_triangle, m, o);
  if (c[0] != C(-1, 3) || c[1] != C(-2, 11))
    return 1;
  auto r = transposed(o);
  hermitian_matrix_product(transposed(m), n, upper_triangle, r, r);
  return c[0] == C(4, 8) && c[1] == C(-8, 24) ? 42 : 2;
}
