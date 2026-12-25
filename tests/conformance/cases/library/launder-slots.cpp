/* cf-test
purpose = "A replacement in one storage slot leaves both adjacent generations valid."
clauses = ["ptr.launder", "basic.life", "intro.object", "expr.new"]
mode = "run"
result = 42
*/
#include <new>
struct Item { int n; };
int main() {
  alignas(Item) unsigned char pool[3*sizeof(Item)];
  auto left = new (pool) const Item{10};
  auto middle = new (pool + sizeof(Item)) const Item{0};
  auto right = new (pool + 2*sizeof(Item)) const Item{30};
  new (pool + sizeof(Item)) const Item{2};
  return left->n + std::launder(middle)->n + right->n;
}
