/* cf-test
purpose = "A prvalue of the destination type needs no transfer constructor"
clauses = ["expr.static.cast", "expr.type.conv", "dcl.init"]
mode = "run"
result = 42
*/
struct X {
  X() = default;
  X(X &&) = delete;
  X(const X &) = delete;
  int n = 42;
};
int main() { return static_cast<X>(X{}).n; }
