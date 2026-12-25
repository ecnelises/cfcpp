/* cf-test
purpose = "The base class handler parameter copies only the matching base subobject."
clauses = ["except.handle", "class.copy.ctor"]
mode = "run"
result = 42
*/
struct Left { int n = 1; };
struct Base {
  int value;
  Base() : value(21) {}
  Base(const Base& x, int v = 2) : value(x.value * v) {}
};
struct Derived : Left, Base {};
int main() {
  try {
    throw Derived{};
  } catch (Base b) {
    return b.value;
  }
}
