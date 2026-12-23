/* cf-test
purpose = "Compare counts with a bit-at-a-time scan of inputs spanning several byte lanes."
clauses = ["bit.count"]
mode = "run"
result = 42
*/
#include <bit>
using namespace std;
int main() {
  unsigned long long s = 5050;
  for (int i = 0; i < 96; ++i) {
    s = s * 6364136223846793005ull + 1442695040888963407ull;
    auto x = (s << (i % 33)) >> (i % 19);
    int low = 64, high = 64, n = 0;
    for (int j = 0; j < 64; ++j)
      if ((x >> j) & 1ull) {
        if (low == 64)
          low = j;
        high = 63 - j;
        ++n;
      }
    if (popcount(x) != n || countr_zero(x) != low || countl_zero(x) != high)
      return 1;
  }
  return 42;
}
