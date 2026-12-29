/* cf-test
purpose = "Reject a bsearch callback returning bool instead of int."
clauses = ["alg.c.library", "cstdlib.syn"]
mode = "diagnose"
code = "E.overload.none"
*/
#include <cstdlib>
int cmp(const void *, const void *) { return 0; }
bool bad(const void *x, const void *y) { return x == y; }
int main() {
  int n = 42;
  std::bsearch(&n, &n, 1, sizeof(int), bad); // cf-fail
  return 42;
}
