/* cf-test
purpose = "An xvalue array initializes the binding elements using the move constructor."
clauses = ["dcl.struct.bind", "class.copy.ctor"]
mode = "run"
result = 42
*/
struct Item {
  int n;
  Item(int value) : n(value) {}
  Item(const Item &) = delete;
  Item(Item &&from) : n(from.n) { from.n = 0; }
};
int main() {
  using Row = Item[2];
  Row source{19, 23};
  auto [a, b] = static_cast<Row &&>(source);
  if (source[0].n || source[1].n)
    return 1;
  return a.n + b.n;
}
