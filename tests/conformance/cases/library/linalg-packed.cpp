/* cf-test
purpose = "Enumerate the four packed orders and check symmetric aliases."
clauses = ["linalg.layout.packed.obs", "linalg.layout.packed.overview"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <linalg>
using namespace std;
using namespace std::linalg;
template <class T, class O>
using Map = layout_blas_packed<T, O>::mapping<extents<int, 4, 4>>;
constexpr bool check() {
  Map<upper_triangle_t, column_major_t> u;
  Map<lower_triangle_t, column_major_t> l;
  Map<upper_triangle_t, row_major_t> r;
  Map<lower_triangle_t, row_major_t> s;
  static_assert(!u.is_always_unique() && u.is_always_exhaustive() &&
                !u.is_always_strided());
  if (u.required_span_size() != 10 || l.is_unique() || r.is_strided())
    return false;
  int n = 0;
  for (int j = 0; j < 4; ++j)
    for (int i = 0; i <= j; ++i, ++n)
      if (u(i, j) != n || u(j, i) != n || s(i, j) != n || s(j, i) != n)
        return false;
  n = 0;
  for (int j = 0; j < 4; ++j)
    for (int i = j; i < 4; ++i, ++n)
      if (l(i, j) != n || l(j, i) != n || r(i, j) != n || r(j, i) != n)
        return false;
  int data[10]{};
  mdspan v(data, u);
  v[1, 3] = 42;
  return v[3, 1] == 42 && data[7] == 42 && v.size() == 16;
}
static_assert(check());
int main() { return check() ? 42 : 0; }
