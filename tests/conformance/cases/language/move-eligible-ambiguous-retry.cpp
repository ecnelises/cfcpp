/* cf-test
purpose = "An ambiguous first resolution in C++20 can retry a mutable copy when returning a parameter."
clauses = ["class.copy.elision", "expr.prim.id.unqual", "class.copy.ctor"]
mode = "run"
[cxx20]
result = 42
[cxx23]
mode = "diagnose"
code = "E.overload.ambiguous"
[cxx26]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
struct X {
  int n;
  X() : n(0) {}
  X(X&) : n(42) {}
  X(X&&, int = 1) : n(1) {}
  X(X&&, double = 2) : n(2) {}
};
X make(X arg) { return arg; } // cf-fail
int main() { return make(X{}).n; }
