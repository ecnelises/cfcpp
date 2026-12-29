/* cf-test
purpose = "Write to the element returned for a mutable base."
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
  int x[] = {1, 4, 8}, key = 4;
  void *p = std::bsearch(&key, x, 3, sizeof(int), cmp);
  if (p != x + 1)
    return 5;
  *static_cast<int *>(p) = 42;
  return x[1];
}
