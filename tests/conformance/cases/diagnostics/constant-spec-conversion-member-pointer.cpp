/* cf-test
purpose = "An explicit-specifier rejects an implicit member pointer test."
clauses = ["dcl.fct.spec", "expr.const"]
mode = "diagnose"
code = "E.init.narrowing"
*/
struct A {
  int i;
};
struct X {
  explicit(&A::i) operator int() const; // cf-fail
};
int main() { return 0; }
