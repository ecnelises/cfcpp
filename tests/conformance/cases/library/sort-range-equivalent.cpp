/* cf-test
purpose = "Check all original payloads without imposing an order within equivalent groups."
clauses = ["sort"]
mode = "run"
result = 42
*/
#include <algorithm>
struct Item {
  int key, value;
};
int main() {
  Item a[129] = {};
  for (int i = 0; i < 129; ++i)
    a[i] = {i * 19 % 9, i};
  std::ranges::sort(a, {}, &Item::key);
  bool seen[129] = {};
  for (int i = 0; i < 129; ++i) {
    int n = a[i].value;
    if (n < 0 || n >= 129 || seen[n] || n * 19 % 9 != a[i].key)
      return 1;
    seen[n] = true;
    if (i > 0 && a[i - 1].key > a[i].key)
      return 2;
  }
  return 42;
}
