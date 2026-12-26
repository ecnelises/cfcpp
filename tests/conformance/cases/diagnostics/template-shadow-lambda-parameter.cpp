/* cf-test
purpose = "Check a lambda parameter before the outer template is used."
clauses = ["temp.local", "expr.prim.lambda"]
mode = "diagnose"
code = "E.template.shadow"
*/
template<int N> auto make() {
  return [](int N) { return N; }; // cf-fail
}
