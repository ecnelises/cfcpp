/* cf-test
purpose = "Use the correct result type for a const base in each edition."
clauses = ["alg.c.library", "cstdlib.syn"]
mode = "run"
result = 42
*/
#include <cstdlib>
#include <type_traits>
int cmp(const void *x, const void *y) {
  int a = *static_cast<const int *>(x), b = *static_cast<const int *>(y);
  return (a > b) - (a < b);
}
int main() {
  const int a[] = {1, 2, 3};
  auto p = std::bsearch(a + 1, a, 3, sizeof(int), cmp);
#if __cplusplus >= 202603L
  static_assert(std::is_same_v<decltype(p), const void *>);
#else
  static_assert(std::is_same_v<decltype(p), void *>);
#endif
  return p == a + 1 ? 42 : 7;
}
