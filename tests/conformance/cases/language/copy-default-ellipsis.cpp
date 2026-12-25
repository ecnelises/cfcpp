/* cf-test
purpose = "A non-template copy constructor may accept an ellipsis after a same-class reference."
clauses = ["class.copy.ctor"]
mode = "run"
result = 42
*/
struct X {
  int n;
  X() : n(0) {}
  X(const X&, ...) : n(21) {}
};
struct Box { X x; };
int main() {
  Box a{};
  Box b(a);
  X c = a.x;
  return c.n + b.x.n;
}
