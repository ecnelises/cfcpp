/* cf-test
purpose = "Reject a named call to implicit assignment with no source"
clauses = ["class.copy.assign", "expr.call"]
mode = "diagnose"
code = "E.overload.none"
*/
struct X { int v; };
void f(X &a) {
  a.operator=(); // cf-fail
}
