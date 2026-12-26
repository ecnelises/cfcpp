/* cf-test
purpose = "A by-value binding evaluates the array expression once and constructs and destroys distinct elements in order."
clauses = ["dcl.struct.bind", "class.copy.ctor", "class.dtor"]
mode = "run"
result = 42
*/
int calls, made, destroyed;
struct Item {
  int n;
  Item(int value) : n(value) {}
  Item(const Item &other) : n(other.n) { made = 10 * made + n; }
  ~Item() { destroyed = 10 * destroyed + n; }
};
using Row = Item[3];
Row &source(Row &row) {
  ++calls;
  return row;
}
int main() {
  Row original{1, 2, 3};
  {
    auto [a, b, c] = source(original);
    if (calls != 1 || made != 123 || destroyed || &b == &original[1])
      return 1;
    a.n = 4;
    if (original[0].n != 1 || c.n != 3)
      return 2;
  }
  return destroyed == 324 ? 42 : 3;
}
