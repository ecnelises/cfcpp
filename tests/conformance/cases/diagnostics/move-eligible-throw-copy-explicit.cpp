/* cf-test
purpose = "Require copy-initialization of the exception from an lvalue."
clauses = ["expr.prim.id.unqual", "except.throw"]
mode = "diagnose"
code = "E.copy.deleted"
years = [26]
*/
struct X {
  X() {}
  explicit X(const X &) {}
};
void f() { throw X{}; } // cf-fail
