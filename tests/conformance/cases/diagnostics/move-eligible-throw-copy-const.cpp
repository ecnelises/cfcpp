/* cf-test
purpose = "Require a const lvalue source when checking an exception copy in C++26."
clauses = ["expr.prim.id.unqual", "except.throw"]
mode = "diagnose"
code = "E.copy.deleted"
years = [26]
*/
struct X {
  X() {}
  X(X &) {}
};
void f() { throw X{}; } // cf-fail
