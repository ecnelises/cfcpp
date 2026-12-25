/* cf-test
purpose = "Laundering checks the live nested object at the replacement address."
clauses = ["intro.object", "ptr.launder", "basic.life"]
mode = "vm-ub"
code = "E.vm.ub.lifetime"
*/
#include <new>
struct Item { int n; };
struct Other { int m; };
struct Store { int id; alignas(Item) unsigned char bytes[sizeof(Item)]; };
int main() {
  Store store{0};
  auto item = new (store.bytes) Item{0};
  new (store.bytes) Other{42};
  return std::launder(item)->n; // cf-fail
}
