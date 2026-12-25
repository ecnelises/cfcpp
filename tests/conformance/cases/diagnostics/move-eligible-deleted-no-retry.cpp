/* cf-test
purpose = "A viable deleted move wins over an available mutable copy even in C++20."
clauses = ["class.copy.elision", "expr.prim.id.unqual", "class.copy.ctor"]
mode = "diagnose"
code = "E.copy.deleted"
*/
struct X {
  X() = default;
  X(X&) {}
  X(X&&) = delete;
};
X make(X arg) { return arg; } // cf-fail
