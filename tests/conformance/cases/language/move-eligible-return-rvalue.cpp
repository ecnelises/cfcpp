/* cf-test
purpose = "Treat a named rvalue reference as a movable argument."
clauses = ["expr.prim.id.unqual", "class.copy.elision"]
mode = "run"
result = 42
*/
struct X {
  int n;
  X(int i = 42) : n(i) {}
  X(const X &) : n(1) {}
  X(X &&x) : n(x.n) { x.n = 2; }
};
X f(X &&a) { return a; }
int main() { return f({}).n; }
