/* cf-test
purpose = "Reject a conversion requiring an lvalue in the single-pass rule."
clauses = ["expr.prim.id.unqual"]
mode = "diagnose"
code = "E.overload.none"
years = [23, 26]
*/
struct X {};
struct Y {
  Y(X &) {}
};
Y f(X a) { return a; } // cf-fail
