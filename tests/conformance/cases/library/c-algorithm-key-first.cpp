/* cf-test
purpose = "Pass the original key first when searching for a record with a different type."
clauses = ["alg.c.library", "cstdlib.syn"]
mode = "run"
result = 42
*/
#include <cstdlib>
struct Item {
  char c;
  int key;
};
int key;
bool correct = true;
extern "C" int compare(const void *k, const void *p) {
  if (k != &key) {
    correct = false;
    return 0;
  }
  return key - static_cast<const Item *>(p)->key;
}
int main() {
  Item a[] = {{'a', 1}, {'b', 5}, {'c', 9}, {'d', 12}};
  for (key = 0; key < 15; ++key) {
    const Item *expected = nullptr;
    for (auto &e : a)
      if (e.key == key)
        expected = &e;
    if (std::bsearch(&key, a, 4, sizeof(Item), compare) != expected)
      return 0;
  }
  return correct ? 42 : 1;
}
