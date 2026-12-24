/* cf-test
purpose = "Check the lvalue copy even if a viable move is selected."
clauses = ["expr.prim.id.unqual", "except.throw"]
mode = "diagnose"
code = "E.copy.deleted"
*/
struct X {
  X() {}
  X(const X &) = delete;
  X(X &&) {}
};
void f() {
  X a;
  throw a; // cf-fail
}
