/* cf-test
purpose = "Sort signed minimum and maximum values through the global C spelling."
clauses = ["alg.c.library", "cstdlib.syn", "headers"]
mode = "run"
result = 42
hosted = true
*/
#include <limits>
#include <stdlib.h>
int cmp(const void *x, const void *y) {
  int a = *static_cast<const int *>(x), b = *static_cast<const int *>(y);
  return (a > b) - (a < b);
}
int main() {
  using L = std::numeric_limits<int>;
  int v[] = {0, L::max(), L::min(), 0};
  ::qsort(v, 4, sizeof(int), cmp);
  return v[0] == L::min() && !v[1] && !v[2] && v[3] == L::max() ? 42 : 7;
}
