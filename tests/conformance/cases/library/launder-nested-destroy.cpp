/* cf-test
purpose = "The destructor of one inner item must not retire its equal-size enclosing provider."
clauses = ["intro.object", "basic.life", "expr.new", "ptr.launder"]
mode = "run"
result = 42
*/
#include <new>
struct Item { int value; ~Item() {} };
struct Store { alignas(Item) unsigned char bytes[sizeof(Item)]; };
int main() {
  Store store;
  auto first = new (store.bytes) Item{0};
  first->~Item();
  auto next = new (store.bytes) Item{42};
  auto result = first->value;
  next->~Item();
  return std::launder(&store) == &store ? result : 0;
}
