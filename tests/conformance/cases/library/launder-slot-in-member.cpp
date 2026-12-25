/* cf-test
purpose = "Launder finds the current object placed in a byte array member and preserves the enclosing record."
clauses = ["intro.object", "basic.life", "ptr.launder"]
mode = "run"
result = 42
*/
#include <new>
struct Item { int n; };
struct Store { int id; alignas(Item) unsigned char bytes[2*sizeof(Item)]; };
int main() {
  Store store{1};
  auto old = new (store.bytes + sizeof(Item)) const Item{0};
  new (store.bytes + sizeof(Item)) const Item{41};
  return store.id + std::launder(old)->n;
}
