/* cf-test
purpose = "An xvalue cannot bind to a const volatile lvalue reference. The C++20 retry can use that copy."
clauses = ["class.copy.elision", "expr.prim.id.unqual", "class.copy.ctor"]
mode = "run"
[cxx20]
result = 42
[cxx23]
mode = "diagnose"
code = "E.copy.deleted"
[cxx26]
mode = "diagnose"
code = "E.copy.deleted"
*/
struct X {
  int n;
  X() : n(0) {}
  X(const volatile X&) : n(42) {}
};
X make(X arg) { return arg; } // cf-fail
int main() { return make(X{}).n; }
