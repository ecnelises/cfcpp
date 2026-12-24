/* cf-test
purpose = "Keep a viable const reference overload on the first C++20 pass."
clauses = ["expr.prim.id.unqual", "class.copy.elision"]
mode = "run"
result = 42
*/
struct X {};
struct Y {
  int n;
  Y(X &) : n(1) {}
  Y(const X &) : n(42) {}
};
Y f(X a) { return a; }
int main() { return f({}).n; }
