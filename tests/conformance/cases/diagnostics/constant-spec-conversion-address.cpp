/* cf-test
purpose = "A conversion function cannot use an object address as its explicit condition."
clauses = ["dcl.fct.spec", "expr.const"]
mode = "diagnose"
code = "E.init.narrowing"
*/
inline int i;
struct X {
  explicit(&i) operator int() const; // cf-fail
};
int main() { return 0; }
