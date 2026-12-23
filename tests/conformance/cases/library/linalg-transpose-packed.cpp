/* cf-test
purpose = "Reverse both triangle tags and swap explicit strides when transposing."
clauses = ["linalg.transp.transposed", "linalg.layout.packed.obs"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <linalg>
using namespace std;
using namespace std::linalg;
constexpr bool check() {
  int data[32]{};
  using E = extents<int, 3, 3>;
  using P = layout_blas_packed<upper_triangle_t, column_major_t>;
  using R = layout_blas_packed<lower_triangle_t, row_major_t>;
  mdspan<int, E, P> m(data, E{});
  auto t = transposed(m);
  static_assert(is_same_v<decltype(t), mdspan<int, E, R>>);
  t[1, 0] = 42;
  if (data[1] != 42 || m[0, 1] != 42)
    return false;
  layout_stride::mapping<E> s(E{}, array{2, 9});
  auto x = transposed(mdspan(data, s));
  if (x.stride(0) != 9 || x.stride(1) != 2)
    return false;
  x[2, 1] = 33;
  return data[20] == 33;
}
static_assert(check());
int main() { return check() ? 42 : 0; }
