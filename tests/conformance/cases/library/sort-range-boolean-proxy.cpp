/* cf-test
purpose = "Swap proxies in a packed boolean vector."
clauses = ["sort", "vector.bool"]
mode = "run"
result = 42
*/
#include <algorithm>
#include <vector>
int main() {
  std::vector<bool> bits(67);
  for (int i = 0; i < 67; ++i)
    bits[i] = (i % 3 == 1);
  std::sort(bits.begin(), bits.end());
  for (int i = 0; i < 67; ++i)
    if (bits[i] != (i >= 45))
      return 2;
  return 42;
}
