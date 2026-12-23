/* cf-test
purpose = "Combine both scalar orders, comparisons, shift directions and two apply signatures."
clauses = ["valarray.binary", "valarray.comparison", "valarray.unary", "valarray.cassign", "valarray.members"]
mode = "run"
result = 42
hosted = true
*/
#include <climits>
#include <type_traits>
#include <valarray>
using namespace std;
int inc(int x) { return x + 1; }
int twice(const int &a) { return a * 2; }
int main() {
  valarray<int> a{1, 2, 3, 4}, b{5, 6, 7, 8};
  valarray<int> c = 2 * a + b - 1L;
  if (c.sum() != 42)
    return 1;
  if ((c != b).min() != true || (!(a < b)).max())
    return 2;
  if ((a.apply(inc) + a.apply(twice)).sum() != 34)
    return 3;
  if (a.shift(-2).sum() != 3 || a.shift(2).sum() != 7 ||
      a.cshift(INT_MIN)[1] != 2)
    return 4;
  if (a.cshift(5)[0] != 2 || a.cshift(-1)[0] != 4)
    return 5;
  valarray<bool> d = (a % 2 == 0) && (b > 5);
  static_assert(is_same_v<decltype(d[0]), bool &>);
  a[d] = 1;
  if (a.sum() != 6)
    return 6;
  int r = 0;
  for (int v : c)
    r += v;
  return r;
}
