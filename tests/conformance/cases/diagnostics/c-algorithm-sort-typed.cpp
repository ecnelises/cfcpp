/* cf-test
purpose = "Reject a comparator taking typed pointers in place of const void pointers."
clauses = ["alg.c.library", "cstdlib.syn"]
mode = "diagnose"
code = "E.overload.none"
*/
#include <cstdlib>
int cmp(const void *, const void *) { return 0; }
int bad(const int *x, const int *y) { return *x - *y; }
int main() {
  int n = 42;
  std::qsort(&n, 1, sizeof(int), bad); // cf-fail
  return 42;
}
