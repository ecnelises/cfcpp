/* cf-test
purpose = "Project a data member of a move-only record."
clauses = ["sort", "alg.req.permutable"]
mode = "run"
result = 42
*/
#include <algorithm>
#include <memory>
struct Item {
  int key;
  Item() : key(-2) {}
  Item(const Item &) = delete;
  Item &operator=(const Item &) = delete;
  Item(Item &&x) noexcept : key(x.key) { x.key = -1; }
  Item &operator=(Item &&x) noexcept {
    key = x.key;
    x.key = -1;
    return *this;
  }
  bool operator<(const Item &b) const { return key < b.key; }
};
int main() {
  Item a[73];
  for (int i = 0; i < 73; ++i)
    a[i].key = 31 * i % 73;
  std::ranges::sort(a, {}, &Item::key);
  for (int i = 0; i < 73; ++i)
    if (a[i].key != i)
      return 2;
  return 42;
}
