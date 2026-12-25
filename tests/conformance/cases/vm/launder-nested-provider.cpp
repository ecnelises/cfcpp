/* cf-test
purpose = "Transparent replacement of a storage provider does not preserve objects previously placed in its buffer."
clauses = ["intro.object", "basic.life", "expr.new"]
mode = "vm-ub"
code = "E.vm.ub.lifetime"
*/
#include <new>
struct Item { int n; };
struct Store { int id; alignas(Item) unsigned char bytes[2*sizeof(Item)]; };
int main() {
  Store store{1};
  auto nested = new (store.bytes) Item{42};
  new (&store) Store{42};
  return nested->n; // cf-fail
}
