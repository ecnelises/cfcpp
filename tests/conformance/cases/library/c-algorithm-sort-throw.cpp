/* cf-test
purpose = "Catch a comparator exception outside qsort."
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
    std::qsort(v, 4, sizeof(int), cmp);
  } catch (int code) {
    return code;
  }
  return 2;
}
