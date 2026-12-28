/* cf-test
purpose = "Reject the template keyword before an ordinary member call."
clauses = ["temp.names", "expr.ref"]
mode = "diagnose"
code = "E.template"
*/
struct X {
  int a() { return 42; }
};
int main() {
  X x;
  return x.template a(); // cf-fail
}
