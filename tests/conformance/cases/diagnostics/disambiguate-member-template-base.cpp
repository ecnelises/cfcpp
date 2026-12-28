/* cf-test
purpose = "Reject the template keyword applied to a non-template base qualifier."
clauses = ["temp.names", "expr.ref"]
mode = "diagnose"
code = "E.template"
*/
struct B {
  int f() { return 42; }
};
struct D : B {};
int main() {
  D d;
  return d.template B::f(); // cf-fail
}
