/* cf-test
purpose = "Check mixed-radix order and zero extents in multidimensional selection."
clauses = ["class.gslice", "gslice.cons", "gslice.access", "gslice.array.fill", "gslice.array.comp.assign"]
mode = "run"
result = 42
hosted = true
*/
#include <valarray>
using namespace std;
int main() {
  valarray<int> a(20);
  for (int i = 0; i < 20; ++i)
    a[i] = i;
  gslice g(1, {2, 2, 2}, {10, 4, 1});
  auto lengths = g.size();
  lengths[0] = 0;
  if (g.size()[0] != 2 || g.stride()[1] != 4 || g.start() != 1)
    return 1;
  valarray<int> b = a[g];
  int expected[] = {1, 2, 5, 6, 11, 12, 15, 16};
  for (int i = 0; i < 8; ++i)
    if (b[i] != expected[i])
      return 2;
  a[g] = 3;
  a[g] *= valarray<int>(2, 8);
  if (a[16] != 6 || a[14] != 14)
    return 3;
  valarray<int> empty = a[gslice(0, {2, 0, 4}, {4, 2, 1})];
  return empty.size() == 0 ? 42 : 4;
}
