/* cf-test
purpose = "Converting a pointer of known null value to bool is still narrowing."
clauses = ["dcl.fct.spec", "expr.const"]
mode = "diagnose"
code = "E.init.narrowing"
*/
struct X {
  explicit(static_cast<int *>(nullptr)) X(int); // cf-fail
};
int main() { return 0; }
