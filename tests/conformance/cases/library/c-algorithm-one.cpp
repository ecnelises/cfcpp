/* cf-test
purpose = "Keep a single object unchanged when sorting and find it only for the matching key."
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
  int n = 42, other = 41;
  std::qsort(&n, 1, sizeof(n), cmp);
  if (std::bsearch(&other, &n, 1, sizeof(n), cmp))
    return 0;
  return n == 42 && std::bsearch(&n, &n, 1, sizeof(n), cmp) == &n ? 42 : 2;
}
