/* cf-test
purpose = "Find an item through the C header with std visible."
clauses = ["alg.c.library", "cstdlib.syn", "headers"]
mode = "run"
result = 42
hosted = true
*/
#include <cstdlib>
#include <stdlib.h>
using namespace std;
int cmp(const void *x, const void *y) {
  int a = *static_cast<const int *>(x), b = *static_cast<const int *>(y);
  return (a > b) - (a < b);
}
int main() {
  int a[] = {3, 1, 2}, key = 1;
  qsort(a, 3, sizeof(int), cmp);
  return ::bsearch(&key, a, 3, sizeof(int), cmp) == a &&
                 bsearch(&key, a, 3, sizeof(int), cmp) == a
             ? 42
             : 3;
}
