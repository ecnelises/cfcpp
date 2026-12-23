/* cf-test
purpose = "Combine element-wise bit operations and logical negation with signed shifts."
clauses = ["valarray.unary", "valarray.cassign", "valarray.binary", "valarray.comparison"]
mode = "run"
result = 42
hosted = true
*/
#include <valarray>
using namespace std;
int main() {
  valarray<int> a{1, 2, 3};
  valarray<int> b{1, 0, 2};
  a <<= b;
  if (a[2] != 12)
    return 1;
  a ^= 3;
  a &= 7;
  a |= b;
  a >>= 1;
  if (a[0] != 0 || a[1] != 0 || a[2] != 3)
    return 2;
  valarray<int> result = (~a & 15) ^ (8 >> b);
  valarray<bool> flags = !a || (b >= 1);
  return flags.min() && result[2] == 14 ? 42 : 3;
}
