/* cf-test
purpose = "Do not retry after selecting a deleted converting constructor."
clauses = ["expr.prim.id.unqual", "class.copy.elision"]
mode = "diagnose"
code = "E.overload.deleted"
*/
struct X {};
struct Y {
  Y(X &) {}
  Y(X &&) = delete;
};
Y f(X a) { return a; } // cf-fail
