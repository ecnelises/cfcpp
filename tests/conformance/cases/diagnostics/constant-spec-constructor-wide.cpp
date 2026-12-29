/* cf-test
purpose = "An integer condition greater than one cannot make a constructor explicit."
clauses = ["dcl.fct.spec", "expr.const"]
mode = "diagnose"
code = "E.init.narrowing"
*/
struct X {
  explicit(42) X(int); // cf-fail
};
int main() { return 0; }
