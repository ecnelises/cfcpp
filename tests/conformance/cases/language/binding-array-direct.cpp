/* cf-test
purpose = "Parenthesized and braced array decompositions can select an explicit element copy constructor."
clauses = ["dcl.struct.bind", "class.copy.ctor", "dcl.init"]
mode = "run"
result = 42
*/
struct Item {
  int n;
  Item(int value) : n(value) {}
  explicit Item(const Item &other) : n(other.n + 1) {}
};
int main() {
  Item input[] = {18, 22};
  auto [a, b](input);
  auto [c, d]{input};
  return a.n == c.n && b.n == d.n ? a.n + d.n : 0;
}
