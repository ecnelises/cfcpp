/* cf-test
purpose = "Assign and accumulate rectangular outer products with optional conjugation."
clauses = ["linalg.algs.blas2.rank1"]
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
  C x[]{{1, 2}, {-1, 3}}, y[]{{2, 3}, {0, 1}, {-1, 2}}, a[6]{};
  mdspan v(x);
  mdspan w(y);
  mdspan m(a, 2, 3);
  matrix_rank_1_update(execution::seq, v, w, m);
  if (m[0, 0] != C(-4, 7) || m[1, 2] != C(-5, -5))
    return 1;
  matrix_rank_1_update_c(v, w, m, m);
  if (m[0, 0] != C(4, 8) || m[1, 1] != C() || m[1, 2] != C(2, -6))
    return 2;
  matrix_rank_1_update_c(execution::unseq, v, w, m);
  return m[0, 0] == C(8, 1) && m[1, 2] == C(7, -1) ? 42 : 3;
}
