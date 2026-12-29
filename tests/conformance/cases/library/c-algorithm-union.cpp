/* cf-test
purpose = "Transfer the active member of a union together with its tag and object representation."
clauses = ["alg.c.library", "cstdlib.syn", "class.union"]
mode = "run"
result = 42
*/
#include <cstdlib>
union Value {
  int i;
  const int *p;
};
struct Item {
  int key;
  Value value;
};
int cmp(const void *a, const void *b) {
  return static_cast<const Item *>(a)->key - static_cast<const Item *>(b)->key;
}
int main() {
  int answer = 40;
  Item rows[] = {{3, {.i = 0}}, {2, {.p = &answer}}, {1, {.i = 2}}};
  std::qsort(rows, 3, sizeof(Item), cmp);
  if (rows[0].key != 1 || rows[1].key != 2 || rows[1].value.p != &answer)
    return 1;
  return rows[0].value.i + *rows[1].value.p;
}
