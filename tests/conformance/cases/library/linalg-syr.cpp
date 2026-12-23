/* cf-test
purpose = "Write only the lower triangle of symmetric rank-one and rank-two updates."
clauses = ["linalg.algs.blas2.symherrank1", "linalg.algs.blas2.rank2"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <linalg>
using namespace std;
using namespace std::linalg;
int main() {
  int x[]{1, 2, -3}, y[]{-1, 0, 2}, a[]{99, 1, 2, 3, 4, 5, 6, 7, 8};
  mdspan v(x);
  mdspan w(y);
  mdspan m(a, 3, 3);
  symmetric_matrix_rank_1_update(execution::par, 2, v, m, lower_triangle);
  if (m[0, 0] != 2 || m[1, 0] != 4 || m[2, 1] != -12 || m[0, 1] != 1 ||
      m[1, 2] != 5)
    return 1;
  symmetric_matrix_rank_2_update(v, w, m, m, lower_triangle);
  if (m[0, 0] != 0 || m[1, 0] != 2 || m[2, 1] != -8 || m[2, 2] != 6 ||
      m[0, 1] != 1 || m[1, 2] != 5)
    return 2;
  symmetric_matrix_rank_1_update(-1, v, m, m, lower_triangle);
  return m[1, 0] == 0 && m[2, 2] == -3 && m[1, 2] == 5 ? 42 : 3;
}
