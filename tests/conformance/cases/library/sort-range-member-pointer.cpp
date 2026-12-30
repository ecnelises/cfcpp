/* cf-test
purpose = "Reorder complete records by a projected data member."
clauses = ["sort", "func.invoke"]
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
  if (std::ranges::sort(a, {}, &Item::key) != a + 65)
    return 2;
  for (int i = 0; i < 65; ++i)
    if (a[i].key != i || a[i].tag * 27 % 65 != i)
      return 1;
  return 42;
}
