/* cf-test
purpose = "Reject a non-const lvalue copy from an eligible parameter."
clauses = ["expr.prim.id.unqual"]
mode = "diagnose"
code = "E.copy.deleted"
years = [23, 26]
*/
struct X {
  X(X &) {}
};
X f(X a) { return a; } // cf-fail
