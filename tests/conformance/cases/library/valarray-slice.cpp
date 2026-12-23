/* cf-test
purpose = "Keep write-through proxy copies and materialize copies from a const source."
clauses = ["class.slice", "slice.ops", "slice.arr.assign", "slice.arr.comp.assign", "slice.arr.fill", "valarray.sub"]
mode = "run"
result = 42
hosted = true
*/
#include <type_traits>
#include <valarray>
using namespace std;
static_assert(!is_default_constructible_v<slice_array<int>>);
int main() {
  slice even(0, 3, 2), odd(1, 3, 2);
  if (even == odd || even != slice(0, 3, 2))
    return 1;
  valarray<int> a{1, 2, 3, 4, 5, 6};
  const auto &source = a;
  auto values = source[even];
  static_assert(is_same_v<decltype(values), valarray<int>>);
  auto proxy = a[odd];
  auto alias = proxy;
  alias = values;
  proxy += valarray<int>{2, 3, 4};
  if (a[3] != 6 || a[5] != 9)
    return 2;
  a[even] = 0;
  if (values.sum() != 9)
    return 3;
  a[even] = a[odd];
  return a.sum() == 36 ? 42 : 4;
}
