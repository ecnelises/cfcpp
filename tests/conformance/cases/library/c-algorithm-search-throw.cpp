/* cf-test
purpose = "Catch a comparator exception outside bsearch."
clauses = ["alg.c.library", "cstdlib.syn", "res.on.exception.handling"]
mode = "run"
result = 42
hosted = true
*/
#include <cstdlib>
int cmp(const void *, const void *) { throw 42; }
int main() {
  int v[] = {1, 2, 3, 4};
  try {
    std::bsearch(v + 1, v, 4, sizeof(int), cmp);
  } catch (int code) {
    return code;
  }
  return 2;
}
