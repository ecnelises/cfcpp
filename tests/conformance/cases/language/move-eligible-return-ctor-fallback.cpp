/* cf-test
purpose = "Retry a converting constructor using an lvalue in C++20."
clauses = ["expr.prim.id.unqual", "class.copy.elision"]
mode = "run"
result = 42
years = [20]
*/
struct X {};
struct Y {
  int n;
  Y(X &) : n(42) {}
};
Y f(X a) { return a; }
int main() { return f({}).n; }
