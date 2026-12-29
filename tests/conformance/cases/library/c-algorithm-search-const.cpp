/* cf-test
purpose = "Assigning a bsearch result from a const array to void pointer becomes ill-formed in C++26."
clauses = ["alg.c.library", "cstdlib.syn"]
mode = "run"
[cxx20]
result = 42
[cxx23]
result = 42
[cxx26]
mode = "diagnose"
code = "E.type.conversion"
*/
#include <cstdlib>
int cmp(const void *, const void *) { return 0; }
const int n = 42;
int main() {
  void *p = std::bsearch(&n, &n, 1, sizeof(int), cmp); // cf-fail
  return p == &n ? 42 : 0;
}
