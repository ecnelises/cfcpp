/* cf-test
purpose = "Use real scaling and diagonal values in packed Hermitian outer products."
clauses = ["linalg.algs.blas2.symherrank1", "linalg.algs.blas2.rank2"]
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
  C x[]{{1, 2}, {0, -1}}, y[]{{3, -1}, {2, 1}}, a[]{{-1, 5}, {2, 1}, {3, 3}};
  using P = layout_blas_packed<upper_triangle_t, column_major_t>;
  mdspan v(x);
  mdspan w(y);
  mdspan<C, extents<int, 2, 2>, P> m(a, 2, 2);
  hermitian_matrix_rank_1_update(execution::par, C(2, 4), v, m, m,
                                 upper_triangle);
  if (a[0] != C(9) || a[1] != C(-2, 3) || a[2] != C(5))
    return 1;
  hermitian_matrix_rank_2_update(execution::seq, v, w, m, m, upper_triangle);
  return a[0] == C(11) && a[1] == C(3, 9) && a[2] == C(3) ? 42 : 2;
}
