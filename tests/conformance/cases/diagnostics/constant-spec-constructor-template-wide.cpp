/* cf-test
purpose = "A narrowing specifier cannot yield a usable constructor template candidate."
clauses = ["dcl.fct.spec", "expr.const"]
mode = "diagnose"
code = "E.overload.none"
*/
struct X {
  template<class T> explicit(sizeof(T)) X(T) {}
};
int main() {
  X x(1); // cf-fail
  return 42;
}
