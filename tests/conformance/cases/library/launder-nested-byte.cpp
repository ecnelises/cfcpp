/* cf-test
purpose = "Objects can use storage provided by a std::byte array at the same address as its enclosing class."
clauses = ["intro.object", "ptr.launder", "basic.life"]
mode = "run"
result = 42
*/
#include <cstddef>
#include <new>
struct Item { int n; };
struct Store { alignas(Item) std::byte bytes[sizeof(Item)]; };
int main() {
  Store store;
  auto old = new (store.bytes) const Item{0};
  new (store.bytes) const Item{42};
  return std::launder(&store) == &store ? std::launder(old)->n : 0;
}
