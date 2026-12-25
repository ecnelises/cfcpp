/* cf-test
purpose = "Reject a named call to deleted implicit assignment"
clauses = ["class.copy.assign"]
mode = "diagnose"
code = "E.assign.deleted"
*/
struct X { const int v; };
void f(X &a, X &b) {
  a.operator=(b); // cf-fail
}
