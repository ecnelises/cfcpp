/* cf-test
purpose = "Floating to bool is not allowed even with an exact floating operand."
clauses = ["dcl.fct.spec", "expr.const"]
mode = "diagnose"
code = "E.init.narrowing"
*/
struct X {
  explicit(1.0) X(int); // cf-fail
};
int main() { return 0; }
