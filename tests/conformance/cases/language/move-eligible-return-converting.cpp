/* cf-test
purpose = "Use an rvalue argument for a converting constructor."
clauses = ["expr.prim.id.unqual", "class.copy.elision"]
mode = "run"
result = 42
*/
struct From {
  int n = 42;
};
struct To {
  int n;
  To(From &) : n(1) {}
  To(From &&x) : n(x.n) {}
};
To f(From a) { return a; }
int main() { return f({}).n; }
