/* cf-test
purpose = "A negative specifier on a conversion function narrows."
clauses = ["dcl.fct.spec", "expr.const"]
mode = "diagnose"
code = "E.init.narrowing"
*/
struct X {
  explicit(-1) operator int() const; // cf-fail
};
int main() { return 0; }
