/* cf-test
purpose = "Diagnose an ordinary function named as a member template-id."
clauses = ["temp.names", "expr.ref"]
mode = "diagnose"
code = "E.template"
*/
struct A {
  int f(int n) { return n; }
};
int main() {
  A a;
  return a.template f<int>(42); // cf-fail
}
