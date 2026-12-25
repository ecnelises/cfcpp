/* cf-test
purpose = "A live enclosing provider does not satisfy the lifetime precondition of launder for a destroyed nested object."
clauses = ["intro.object", "ptr.launder", "basic.life"]
mode = "vm-ub"
code = "E.vm.ub.lifetime"
*/
#include <new>
struct Item { int n; ~Item() {} };
struct Store { alignas(Item) unsigned char bytes[sizeof(Item)]; };
int main() {
  Store store;
  auto item = new (store.bytes) Item{42};
  item->~Item();
  return std::launder(item)->n; // cf-fail
}
