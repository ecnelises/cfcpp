/* cf-test
purpose = "Enumerate a generalized slice and write across masked and indirectly indexed subsets."
clauses = ["valarray.sub", "gslice.access", "gslice.array.assign", "indirect.array.assign", "mask.array.comp.assign"]
mode = "run"
result = 42
hosted = true
*/
#include <type_traits>
#include <valarray>
using namespace std;
int main() {
  valarray<int> a{1, 2, 3, 4, 5, 6, 7, 8};
  auto mask =
      a[valarray<bool>{false, true, false, true, false, true, false, true}];
  mask += valarray<int>(10, 4);
  if (a[1] != 12 || a[7] != 18)
    return 1;
  auto selected = a[gslice(0, {2, 2}, {4, 2})];
  valarray<int> read(selected);
  if (read[0] != 1 || read[1] != 3 || read[2] != 5 || read[3] != 7)
    return 2;
  selected = mask;
  if (a[0] != 12 || a[4] != 16)
    return 3;
  auto x = a[valarray<size_t>{7, 5, 2, 3}];
  auto y = a[valarray<size_t>{0, 1, 4, 6}];
  y = x;
  if (a[0] != 18 || a[4] != 14)
    return 4;
  return 42;
}
