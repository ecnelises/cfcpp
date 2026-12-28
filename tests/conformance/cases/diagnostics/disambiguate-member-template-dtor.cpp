/* cf-test
purpose = "Reject the template keyword immediately before a destructor."
clauses = ["temp.names", "expr.ref"]
mode = "diagnose"
code = "E.template"
*/
struct X {};
void f(X &x) {
  x.X::template ~X(); // cf-fail
}
