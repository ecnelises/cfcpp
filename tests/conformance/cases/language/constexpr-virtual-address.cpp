/* cf-test
purpose = "Recover the dynamic object for a virtual member pointer, cross-cast, array element and deleting destructor."
clauses = ["expr.dynamic.cast", "expr.const", "expr.add", "class.virtual", "expr.delete"]
mode = "run"
result = 42
*/
struct Left {
  virtual constexpr int g() const { return 0; }
  virtual constexpr ~Left() {}
};
struct Right {
  int tag = 1;
  virtual constexpr int f() const { return 0; }
  virtual constexpr ~Right() {}
};
struct Item : Left, Right {
  int value = 14;
  constexpr int f() const override { return value; }
  constexpr ~Item() override {}
};
struct Block {
  int before;
  Item items[3];
  int after;
};
constexpr int test() {
  Block block{};
  Right *base = block.items + 1;
  auto method = &Right::f;
  int sum = (base->*method)();
  auto item = dynamic_cast<Item *>(base);
  if (item - block.items != 1 || dynamic_cast<void *>(base) != item)
    return 1;
  if (dynamic_cast<Left *>(base) != static_cast<Left *>(item))
    return 2;
  sum += item[1].f();
  Right *owned = new Item;
  sum += owned->f();
  delete owned;
  return sum;
}
static_assert(test() == 42);
int main() { return test(); }
