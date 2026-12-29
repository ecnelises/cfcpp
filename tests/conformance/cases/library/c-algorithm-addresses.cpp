/* cf-test
purpose = "Invoke the comparison function on actual array elements throughout sorting."
clauses = ["alg.c.library", "cstdlib.syn"]
mode = "run"
result = 42
*/
#include <cstdlib>
int a[] = {7, 8, 1, 4, 4, 3, 7, 2, 3, 1};
bool inside(const void *p) {
  for (int &n : a)
    if (p == &n)
      return true;
  return false;
}
bool ok = true;
int less(const void *p, const void *q) {
  if (!inside(p) || !inside(q))
    ok = false;
  return *static_cast<const int *>(p) - *static_cast<const int *>(q);
}
int main() {
  std::qsort(a, 10, sizeof(int), less);
  for (int i = 1; i < 10; ++i)
    if (a[i] < a[i - 1])
      return 1;
  return ok ? 42 : 2;
}
