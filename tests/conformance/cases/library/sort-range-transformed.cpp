/* cf-test
purpose = "Compare transformed keys in descending order."
clauses = ["sort", "alg.req.sortable"]
mode = "run"
result = 42
*/
#include <algorithm>
struct Item {
  int key, tag;
  constexpr int get() const { return key; }
};
int main() {
  Item a[65] = {};
  for (int i = 0; i < 65; ++i)
    a[i] = {i * 27 % 65, i};
  if (std::ranges::sort(a, std::ranges::greater{},
                        [](const Item &v) { return -v.key; }) != a + 65)
    return 2;
  for (int i = 0; i < 65; ++i)
    if (a[i].key != i || a[i].tag * 27 % 65 != i)
      return 1;
  return 42;
}
