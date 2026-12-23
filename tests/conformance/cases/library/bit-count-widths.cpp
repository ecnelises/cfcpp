/* cf-test
purpose = "Count both ends of every unsigned width at run time, including the zero input."
clauses = ["bit.count", "bit.pow.two"]
mode = "run"
result = 42
*/
#include <bit>
using namespace std;
template <class T> bool powers(T zero) {
  int w = sizeof(T) * 8;
  if (countl_zero(zero) != w || countr_zero(zero) != w || popcount(zero) != 0)
    return false;
  for (int i = 0; i < w; ++i) {
    T x = static_cast<T>(1ull << i);
    T y = static_cast<T>(~x);
    if (countl_zero(x) != w - i - 1 || countr_zero(x) != i || popcount(x) != 1)
      return false;
    if (countl_one(y) != w - i - 1 || countr_one(y) != i ||
        popcount(y) != w - 1)
      return false;
    if (bit_width(x) != i + 1 || bit_floor(x) != x || bit_ceil(x) != x)
      return false;
  }
  return true;
}
int main() {
  return powers<unsigned char>(0) && powers<unsigned short>(0) &&
                 powers<unsigned>(0) && powers<unsigned long>(0) &&
                 powers<unsigned long long>(0)
             ? 42
             : 1;
}
