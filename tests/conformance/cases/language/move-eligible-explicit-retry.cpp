/* cf-test
purpose = "The C++20 retry excludes an explicit constructor that could have taken the xvalue."
clauses = ["class.copy.elision", "expr.prim.id.unqual", "class.copy.ctor"]
mode = "run"
[cxx20]
result = 42
[cxx23]
mode = "diagnose"
code = "E.init.explicit"
[cxx26]
mode = "diagnose"
code = "E.init.explicit"
*/
struct X {
  int n;
  X() : n(1) {}
  X(X&, int i = 42) : n(i) {}
  explicit X(const X&) : n(2) {}
};
X make(X arg) { return arg; } // cf-fail
int main() { return make(X{}).n; }
