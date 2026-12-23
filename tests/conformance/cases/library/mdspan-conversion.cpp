/* cf-test
purpose = "Convert to const elements, swap a default view and index with spans and arrays."
clauses = ["mdspan.mdspan.cons", "mdspan.mdspan.members", "mdspan.accessor.default.members"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
*/
#include <mdspan>
using namespace std;
using View = mdspan<int, extents<int, 2, dynamic_extent>>;
using R = mdspan<const int, dextents<size_t, 2>>;
static_assert(is_trivially_copyable_v<View>);
static_assert(is_default_constructible_v<View>);
static_assert(!is_default_constructible_v<mdspan<int, extents<int, 3, 3>>>);
static_assert(!is_default_constructible_v<mdspan<int, extents<int>>>);
static_assert(is_convertible_v<View, R>);
static_assert(!is_convertible_v<R, View>);
int main() {
  int raw[6]{};
  View v(raw, 3);
  int indices[2]{1, 2};
  v[span<int, 2>{indices}] = 42;
  R r = v;
  View empty;
  swap(empty, v);
  if (empty.empty() || !v.empty() || v.data_handle())
    return 1;
  return r[array<int, 2>{1, 2}];
}
