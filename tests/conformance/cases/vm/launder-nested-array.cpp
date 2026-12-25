/* cf-test
purpose = "Storage provided by one member of a nested array is distinct from the enclosing array and record."
clauses = ["intro.object", "basic.life", "ptr.launder"]
mode = "vm-ub"
code = "E.vm.ub.lifetime"
*/
#include <new>
struct Item { int n; };
struct Store { int id; alignas(Item) unsigned char bytes[2*sizeof(Item)]; };
struct Envelope { Store parts[2]; };
int main() {
  Envelope env{{{1}, {2}}};
  auto old = new (env.parts[1].bytes + sizeof(Item)) const Item{0};
  new (env.parts[1].bytes + sizeof(Item)) const Item{41};
  return env.parts[0].id + old->n; // cf-fail
}
