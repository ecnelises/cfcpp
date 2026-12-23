/* cf-test
purpose = "Reflect a packed triangle in symmetric matrix-vector products."
clauses = ["linalg.algs.blas2.symv"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <linalg>
using namespace std;
using namespace std::linalg;
int main() {
  using P = layout_blas_packed<upper_triangle_t, column_major_t>;
  int a[]{2, -1, 3, 4, 0, 5}, x[]{1, 2, -3}, y[]{87, 23, 1};
  mdspan<int, extents<int, 3, 3>, P> m(a, 3, 3);
  mdspan v(x);
  mdspan w(y);
  symmetric_matrix_vector_product(execution::seq, m, upper_triangle, v, w);
  if (w[0] != -12 || w[1] != 5 || w[2] != -11)
    return 1;
  symmetric_matrix_vector_product(transposed(m), lower_triangle, v,
                                  scaled(-2, w), w);
  return w[0] == 12 && w[1] == -5 && w[2] == 11 ? 42 : 2;
}
