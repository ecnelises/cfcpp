/* cf-test
purpose = "Empty searches and sorts do not access an element or invoke a callback."
clauses = ["alg.c.library", "cstdlib.syn"]
mode = "run"
result = 42
*/
#include <cstdlib>
int calls;
int cmp(const void *, const void *) {
  ++calls;
  return 0;
}
int main() {
  int x = 1;
  std::qsort(&x, 0, sizeof(int), cmp);

  if (std::bsearch(&x, &x, 0, sizeof(int), cmp) != nullptr || calls)
    return 13;
  return std::bsearch(&x, &x, 1, sizeof(int), cmp) == &x && calls > 0 ? 42 : 1;
}
