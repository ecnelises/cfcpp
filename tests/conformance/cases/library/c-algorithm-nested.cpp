/* cf-test
purpose = "Reenter qsort on an independent range inside a comparison."
clauses = ["alg.c.library", "cstdlib.syn"]
mode = "run"
result = 42
*/
#include <cstdlib>
int cmp(const void *x, const void *y) {
  int a = *static_cast<const int *>(x), b = *static_cast<const int *>(y);
  return (a > b) - (a < b);
}
int nested(const void *a, const void *b) {
  int x[] = {2, 1, 4};
  std::qsort(x, 3, sizeof(int), cmp);
  return x[0] == 1 && x[1] == 2 && x[2] == 4 ? cmp(a, b) : 0;
}
int main() {
  int numbers[] = {6, 3, 1, 8, 2};
  std::qsort(numbers, 5, sizeof(int), nested);
  for (int i = 1; i < 5; ++i)
    if (numbers[i - 1] >= numbers[i])
      return 4;
  return 42;
}
