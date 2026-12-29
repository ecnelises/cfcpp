/* cf-test
purpose = "Sort padded records without losing pointer provenance or the associated scalar fields."
clauses = ["alg.c.library", "cstdlib.syn"]
mode = "run"
result = 42
*/
#include <cstdlib>
struct Data {
  int n;
  char tag;
  int *p;
};
int compare(const void *p, const void *q) {
  auto a = static_cast<const Data *>(p), b = static_cast<const Data *>(q);
  if (a->n != *a->p || b->n != *b->p)
    return -1;
  return a->n - b->n;
}
int main() {
  int x[] = {6, 4, 1, 2, 5, 3};
  Data a[6];
  for (int i = 0; i < 6; ++i)
    a[i] = {x[i], char('a' + x[i]), &x[i]};
  std::qsort(a, 6, sizeof(Data), compare);
  for (int i = 0; i < 6; ++i)
    if (a[i].n != 1 + i || *a[i].p != 1 + i || a[i].tag != 'b' + i)
      return 4;
  const Data *v = a;
  if (std::bsearch(a + 4, v, 6, sizeof(Data), compare) != a + 4)
    return 8;
  return 42;
}
