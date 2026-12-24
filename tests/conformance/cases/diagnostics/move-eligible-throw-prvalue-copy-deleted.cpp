/* cf-test
purpose = "Check the lvalue copy even for a prvalue exception."
clauses = ["expr.prim.id.unqual", "except.throw"]
mode = "diagnose"
code = "E.copy.deleted"
*/
struct X {
  X() {}
  X(const X &) = delete;
};
void f() { throw X{}; } // cf-fail
