/* cf-test
purpose = "Multiply rectangular and transposed views including an aliased scaled addend."
clauses = ["linalg.algs.blas2.gemv"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <linalg>
using namespace std;
using namespace std::linalg;
int main() {
  int a[]{2, -1, 3, 0, 1, 4}, x[]{2, 3, 1}, y[]{77, 88};
  mdspan<int, extents<int, 2, 3>> m(a, 2, 3);
  mdspan v(x);
  mdspan w(y);
  matrix_vector_product(m, v, w);
  if (w[0] != 4 || w[1] != 7)
    return 1;
  matrix_vector_product(execution::par, scaled(3, m), v, scaled(-2, w), w);
  if (w[0] != 4 || w[1] != 7)
    return 2;
  matrix_vector_product(transposed(m), w, v);
  return v[0] == 8 && v[1] == 3 && v[2] == 40 ? 42 : 3;
}
