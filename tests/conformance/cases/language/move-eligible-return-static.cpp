/* cf-test
purpose = "Preserve the lvalue category of a static local."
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
X f() {
  static X a;
  return a;
}
int main() { return f().n == 1 && f().n == 1 ? 42 : 1; }
