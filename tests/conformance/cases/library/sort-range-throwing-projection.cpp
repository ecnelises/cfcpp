/* cf-test
purpose = "Propagate a projection exception without further calls."
clauses = ["sort"]
mode = "run"
result = 42
*/
#include <algorithm>
int main() {
  int a[67] = {}, n = 0;
  for (int i = 0; i < 67; ++i)
    a[i] = i * 37 % 67;
  try {
    std::ranges::sort(a, {}, [&](int x) {
      if (++n == 47)
        throw 42;
      return x;
    });
  } catch (int k) {
    return n == 47 ? k : 0;
  }
  return 1;
}
