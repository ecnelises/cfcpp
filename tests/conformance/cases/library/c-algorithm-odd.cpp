/* cf-test
purpose = "Sort records with an odd stride in a subarray and keep both sentinels."
clauses = ["alg.c.library", "cstdlib.syn"]
mode = "run"
result = 42
*/
#include <cstdlib>
struct R {
  unsigned char a, b, c;
};
static_assert(sizeof(R) == 3);
extern "C" int compare(const void *p, const void *q) {
  return static_cast<const R *>(q)->a - static_cast<const R *>(p)->a;
}
int main() {
  R x[] = {{0, 1, 2},   {1, 11, 21}, {2, 12, 22}, {3, 13, 23},
           {5, 15, 25}, {4, 14, 24}, {6, 7, 8}};
  std::qsort(x + 1, 5, sizeof(R), compare);
  for (int i = 1; i < 6; i++)
    if (x[i].a != 6 - i || x[i].b != 16 - i || x[i].c != 26 - i)
      return 3;
  return x[0].a == 0 && x[6].a == 6 ? 42 : 4;
}
