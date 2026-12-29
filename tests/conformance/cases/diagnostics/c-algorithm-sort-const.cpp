/* cf-test
purpose = "Reject a const range passed to qsort."
clauses = ["alg.c.library", "cstdlib.syn"]
mode = "diagnose"
code = "E.overload.none"
*/
#include <cstdlib>
int cmp(const void *, const void *) { return 0; }
const int n[] = {1};
int main() {
  std::qsort(n, 1, sizeof(int), cmp); // cf-fail
  return 42;
}
