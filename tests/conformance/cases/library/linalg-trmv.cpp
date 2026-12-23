/* cf-test
purpose = "Skip unstored entries and bypass division for implicit unit diagonals."
clauses = ["linalg.algs.blas2.trmv", "linalg.algs.blas2.trsv", "linalg.tags.diagonal"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <linalg>
using namespace std;
using namespace std::linalg;
struct Watch {
  using offset_policy = Watch;
  using element_type = int;
  using reference = int &;
  using data_handle_type = int *;
  int *invalid;
  reference access(int *p, size_t i) const noexcept {
    if (i / 3 >= i % 3)
      ++*invalid;
    return p[i];
  }
  int *offset(int *p, size_t i) const noexcept { return p + i; }
};
int main() {
  int invalid = 0, a[]{100, 2, 3, 100, 100, 4, 100, 100, 100}, x[]{1, -2, 3},
      y[]{1, 2, 3};
  using E = extents<int, 3, 3>;
  mdspan<int, E, layout_right, Watch> m(a, layout_right::mapping<E>{},
                                        Watch{&invalid});
  mdspan v(x);
  mdspan w(y);
  triangular_matrix_vector_product(execution::par_unseq, m, upper_triangle,
                                   implicit_unit_diagonal, v, scaled(3, w), w);
  if (w[0] != 9 || w[1] != 16 || w[2] != 12)
    return 1;
  triangular_matrix_vector_product(m, upper_triangle, implicit_unit_diagonal,
                                   v);
  if (v[0] != 6 || v[1] != 10 || v[2] != 3)
    return 2;
  int calls = 0;
  triangular_matrix_vector_solve(m, upper_triangle, implicit_unit_diagonal, v,
                                 [&](int, int) {
                                   ++calls;
                                   return 0;
                                 });
  return !invalid && !calls && v[0] == 1 && v[1] == -2 && v[2] == 3 ? 42 : 3;
}
