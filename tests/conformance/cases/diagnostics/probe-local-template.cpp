/* cf-test
purpose = "Tentative parsing during template instantiation cannot hide a redeclaration."
clauses = ["basic.scope.block", "temp.inst", "expr.type.conv"]
mode = "diagnose"
code = "E.decl.redefinition"
*/
template<class T> int f(T value) {
  int x = (T(value) + 1);
  T value = T(x); // cf-fail
  return value;
}
int main() { return f(1); }
