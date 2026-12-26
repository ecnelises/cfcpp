/* cf-test
purpose = "Direct initialization of the hidden class object considers an explicit copy constructor."
clauses = ["dcl.struct.bind", "dcl.init", "class.copy.ctor"]
mode = "run"
result = 42
*/
struct Item {
  int n;
  Item(int value) : n(value) {}
  explicit Item(const Item &other) : n(other.n + 1) {}
};
int main() {
  Item source(20);
  auto [a](source);
  auto [b]{source};
  return a + b;
}
