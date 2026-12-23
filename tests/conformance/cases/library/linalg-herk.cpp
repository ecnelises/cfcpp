/* cf-test
purpose = "Conjugate columns and preserve the untouched triangle in Hermitian rank updates."
clauses = ["linalg.algs.blas3.rankk", "linalg.algs.blas3.rank2k"]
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
  C x[]{{1, 2}, {0, -1}, {3, -1}, {2, 1}},
      a[]{{-1, 5}, {2, 1}, {51, -2}, {3, 3}};
  mdspan m(x, 2, 2);
  mdspan r(a, 2, 2);
  hermitian_matrix_rank_k_update(execution::par, C(2, 4), m, r, r,
                                 upper_triangle);
  if (a[0] != C(11) || a[1] != C(2, 11) || a[2] != C(51, -2) || a[3] != C(33))
    return 1;
  hermitian_matrix_rank_2k_update(m, m, r, upper_triangle);
  return a[0] == C(12) && a[1] == C(0, 10) && a[2] == C(51, -2) && a[3] == C(30)
             ? 42
             : 2;
}
