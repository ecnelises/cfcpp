/* cf-test
purpose = "Ignore imaginary diagonal parts and conjugate reflected entries."
clauses = ["linalg.algs.blas2.hemv", "linalg.general"]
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
  C a[]{{2, 7}, {0, 3}, {99, 97}, {4, 8}}, x[]{{1, -1}, {2, 1}}, y[2]{};
  mdspan m(a, 2, 2);
  mdspan v(x);
  mdspan w(y);
  hermitian_matrix_vector_product(m, upper_triangle, v, w);
  if (w[0] != C(-1, 4) || w[1] != C(5, 1))
    return 1;
  hermitian_matrix_vector_product(execution::par, conjugate_transposed(m),
                                  lower_triangle, v, w, w);
  return w[0] == C(-2, 8) && w[1] == C(10, 2) ? 42 : 2;
}
