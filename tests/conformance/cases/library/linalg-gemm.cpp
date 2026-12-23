/* cf-test
purpose = "Multiply rectangular views into a strided destination and handle empty inner sums."
clauses = ["linalg.algs.blas3.gemm"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <linalg>
using namespace std;
using namespace std::linalg;
int main() {
  int a[]{1, 2, 3, 4, -1, 1}, b[]{2, 3, -1, 4, 0, -2}, c[8]{};
  mdspan<int, extents<int, 2, 3>> m(a, 2, 3);
  mdspan n(b, 3, 2);
  layout_stride::mapping<dims<2>> map(dims<2>(2, 2), array{4, 1});
  mdspan o(c, map);
  matrix_product(m, n, o);
  if (o[0, 0] != 0 || o[0, 1] != 5 || o[1, 0] != 9 || o[1, 1] != 6)
    return 1;
  matrix_product(execution::par, scaled(3, m), n, scaled(-2, o), o);
  if (o[0, 0] != 0 || o[0, 1] != 5 || o[1, 0] != 9 || o[1, 1] != 6 || c[2] ||
      c[3] || c[6] || c[7])
    return 2;
  matrix_product(mdspan(a, 2, 0), mdspan(b, 0, 2), o);
  return o[0, 0] == 0 && o[0, 1] == 0 && o[1, 0] == 0 && o[1, 1] == 0 ? 42 : 3;
}
