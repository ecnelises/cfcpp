/* cf-test
purpose = "Keep references across equal-sized assignment and expose contiguous iterators."
clauses = ["valarray.range", "valarray.access", "valarray.assign", "valarray.special"]
mode = "run"
result = 42
hosted = true
*/
#include <iterator>
#include <type_traits>
#include <utility>
#include <valarray>
using namespace std;
int main() {
  int raw[] = {1, 2, 3, 4};
  valarray a(raw, 4);
  static_assert(is_same_v<decltype(a), valarray<int>>);
  int *old = &a[0];
  valarray<int> v{7, 8, 9, 10};
  a = v;
  if (&a[0] != old || a[1] != 8)
    return 1;
  a += a[0];
  if (a[1] != 15 || a[3] != 17)
    return 2;
  auto moved = std::move(a);
  if (&moved[0] != old || std::end(moved) - std::begin(moved) != 4)
    return 3;
  v.resize(6, 7);
  if (v.sum() != 42)
    return 4;
  v.resize(6);
  if (v.sum() != 0)
    return 5;
  std::swap(v, moved);
  if (v.size() != 4 || moved.size() != 6)
    return 6;
  const auto &r = v;
  valarray copy = r[slice(0, 2, 2)];
  if (copy[0] != 14 || copy[1] != 16)
    return 7;
  return 42;
}
