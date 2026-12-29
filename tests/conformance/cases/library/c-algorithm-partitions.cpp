/* cf-test
purpose = "Sort every binary input of length up to six and check the exact multiset."
clauses = ["alg.c.library", "cstdlib.syn"]
mode = "run"
result = 42
*/
#include <cstdlib>
int cmp(const void *x, const void *y) {
  int a = *static_cast<const int *>(x), b = *static_cast<const int *>(y);
  return (a > b) - (a < b);
}
int main() {
  int a[6];
  for (int n = 0; n <= 6; ++n)
    for (int mask = 0; mask < (1 << n); ++mask) {
      int ones = 0;
      for (int i = 0; i < n; ++i) {
        a[i] = (mask >> i) & 1;
        ones += a[i];
      }
      std::qsort(a, n, sizeof(int), cmp);
      for (int i = 0; i < n; ++i)
        if (a[i] != (i >= n - ones))
          return 8;
    }
  return 42;
}
