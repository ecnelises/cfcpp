/* cf-test
purpose = "Propagate a comparison exception from a non-parallel sort."
clauses = ["sort"]
mode = "run"
result = 42
*/
#include <algorithm>
int main() {
  int a[70] = {}, n = 0;
  for (int i = 0; i < 70; ++i)
    a[i] = i * 23 % 70;
  try {
    std::sort(a, a + 70, [&](int x, int y) {
      if (++n == 35)
        throw 42;
      return x < y;
    });
  } catch (int k) {
    return n == 35 ? k : 0;
  }
  return 1;
}
