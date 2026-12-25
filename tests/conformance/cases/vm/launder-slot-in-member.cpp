/* cf-test
purpose = "An object in a byte array member has its own generation independent of the enclosing record."
clauses = ["intro.object", "basic.life", "ptr.launder"]
mode = "vm-ub"
code = "E.vm.ub.lifetime"
*/
#include <new>
struct Item { int n; };
struct Store { int id; alignas(Item) unsigned char bytes[2*sizeof(Item)]; };
int main() {
  Store store{1};
  auto old = new (store.bytes + sizeof(Item)) const Item{0};
  new (store.bytes + sizeof(Item)) const Item{41};
  return store.id + old->n; // cf-fail
}
