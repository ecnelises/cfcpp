/* cf-test
purpose = "Select a const rvalue constructor for a const parameter."
clauses = ["expr.prim.id.unqual"]
mode = "run"
result = 42
*/
struct X {
  int n = 42;
  X() {}
  X(const X &) : n(1) {}
  X(const X &&) : n(42) {}
};
X f(const X a) { return a; }
int main() { return f(X{}).n; }
