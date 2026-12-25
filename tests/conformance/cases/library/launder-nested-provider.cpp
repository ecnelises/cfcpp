/* cf-test
purpose = "The smallest containing byte array provides storage, while its own provider remains live."
clauses = ["intro.object", "basic.life", "ptr.launder"]
mode = "run"
result = 42
*/
#include <new>
struct Item { int n; };
struct Box { int id; alignas(Item) unsigned char bytes[sizeof(Item)]; };
struct Outer { int id; alignas(Box) unsigned char data[sizeof(Box)]; };
int main() {
  Outer outer{1};
  auto box = new (outer.data) Box{2};
  auto old = new (box->bytes) const Item{0};
  new (box->bytes) const Item{39};
  return outer.id + box->id + std::launder(old)->n;
}
