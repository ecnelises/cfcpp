/* cf-test
purpose = "A retained pointer into a std::byte array cannot read a non-transparent replacement."
clauses = ["intro.object", "ptr.launder", "basic.life"]
mode = "vm-ub"
code = "E.vm.ub.lifetime"
*/
#include <cstddef>
#include <new>
struct Item { int n; };
struct Store { alignas(Item) std::byte bytes[sizeof(Item)]; };
int main() {
  Store store;
  auto old = new (store.bytes) const Item{0};
  new (store.bytes) const Item{42};
  return old->n; // cf-fail
}
