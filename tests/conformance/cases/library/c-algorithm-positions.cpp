/* cf-test
purpose = "Check every hit and miss before, inside and after sorted prefixes."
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
  int values[12];
  for (int i = 0; i < 12; ++i)
    values[i] = 2 * i;
  for (int n = 0; n <= 12; ++n)
    for (int k = -1; k <= 2 * n; ++k) {
      int *expected =
          k >= 0 && k < 2 * n && !(k % 2) ? values + k / 2 : nullptr;
      if (std::bsearch(&k, values, n, sizeof(int), cmp) != expected)
        return 1;
    }
  return 42;
}
