/* cf-test
purpose = "Retry overload resolution as an lvalue for a non-const copy in C++20."
clauses = ["expr.prim.id.unqual", "class.copy.elision"]
mode = "run"
result = 42
years = [20]
*/
struct X {
  int n = 42;
  X() {}
  X(X &x) : n(x.n) {}
};
X f(X a) { return a; }
int main() { return f(X{}).n; }
