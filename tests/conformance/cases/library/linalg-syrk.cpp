/* cf-test
purpose = "Use each column of rectangular inputs in packed symmetric rank updates."
clauses = ["linalg.algs.blas3.rankk", "linalg.algs.blas3.rank2k"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <linalg>
using namespace std;
using namespace std::linalg;
int main() {
  int x[]{1, 2, 3, -1, 0, 2}, y[]{2, 1, 0, -1, 2, 1}, a[3]{};
  using P = layout_blas_packed<lower_triangle_t, row_major_t>;
  mdspan m(x, 2, 3);
  mdspan n(y, 2, 3);
  mdspan<int, extents<int, 2, 2>, P> r(a, 2, 2);
  symmetric_matrix_rank_k_update(-2, m, r, lower_triangle);
  if (a[0] != -28 || a[1] != -10 || a[2] != -10)
    return 1;
  symmetric_matrix_rank_2k_update(execution::par, m, n, r, r, lower_triangle);
  if (a[0] != -20 || a[1] != -6 || a[2] != -4)
    return 2;
  symmetric_matrix_rank_k_update(execution::seq, 4, mdspan(x, 2, 0), r, r,
                                 lower_triangle);
  return a[0] == -20 && a[1] == -6 && a[2] == -4 ? 42 : 3;
}
