/* cf-test
purpose = "Deduce scalar, vector and matrix views from distinct handle and shape arguments."
clauses = ["mdspan.mdspan.overview", "over.match.class.deduct"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
*/
#include <mdspan>
using namespace std;
int main() {
  int raw[6]{};
  int *ptr = raw;
  mdspan v(raw, 2, 3);
  static_assert(is_same_v<decltype(v), mdspan<int, dextents<size_t, 2>>>);
  v[1, 2] = 42;
  mdspan a(raw);
  static_assert(is_same_v<decltype(a), mdspan<int, extents<size_t, 6>>>);
  mdspan s(ptr);
  static_assert(is_same_v<decltype(s), mdspan<int, extents<size_t>>>);
  s[] = 1;
  mdspan b(ptr, array<int, 2>{3, 2});
  mdspan c(ptr, extents<short, 3, 2>{});
  mdspan d(ptr, layout_left::mapping(extents<short, 3, 2>{}));
  return a[0] == 1 && b[2, 1] == 42 && d[2, 1] == 42 ? c[2, 1] : 2;
}
