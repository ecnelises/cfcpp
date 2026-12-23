/* cf-test
purpose = "Apply a supplied division to each residual and preserve a separate right-hand side."
clauses = ["linalg.algs.blas2.trsv"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <linalg>
using namespace std;
using namespace std::linalg;
int main() {
  int a[]{2, -1, 6, 3}, x[]{2, 12}, y[2]{}, calls = 0;
  mdspan m(a, 2, 2);
  mdspan v(x);
  mdspan w(y);
  auto divide = [&](int s, int p) {
    ++calls;
    return s / p;
  };
  triangular_matrix_vector_solve(execution::par, m, lower_triangle,
                                 explicit_diagonal, v, w, divide);
  if (calls != 2 || w[0] != 1 || w[1] != 2 || v[1] != 12)
    return 1;
  triangular_matrix_vector_solve(execution::seq, m, upper_triangle,
                                 explicit_diagonal, v, divide);
  return calls == 4 && v[0] == 3 && v[1] == 4 ? 42 : 2;
}
