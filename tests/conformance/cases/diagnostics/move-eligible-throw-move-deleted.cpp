/* cf-test
purpose = "Diagnose the deleted move selected for a throw operand."
clauses = ["expr.prim.id.unqual", "except.throw"]
mode = "diagnose"
code = "E.copy.deleted"
*/
struct X {
  X() {}
  X(const X &) {}
  X(X &&) = delete;
};
void f() {
  X a;
  throw a; // cf-fail
}
