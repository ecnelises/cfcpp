/* cf-test
purpose = "A constructor template uses its deduced parameter type to supply the explicit condition."
clauses = ["dcl.fct.spec", "expr.const"]
mode = "run"
result = 42
*/
struct X {
  template<class T> explicit(sizeof(T)) X(T) {}
};
int main() {
  X x('a');
  return 42;
}
