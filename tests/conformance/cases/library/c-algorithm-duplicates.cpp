/* cf-test
purpose = "Allow any matching entry in a run of equal elements."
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
  int numbers[] = {0, 1, 1, 1, 2, 3}, key = 1;
  void *p = std::bsearch(&key, numbers, 6, sizeof(int), cmp);
  return p == numbers + 1 || p == numbers + 2 || p == numbers + 3 ? 42 : 1;
}
