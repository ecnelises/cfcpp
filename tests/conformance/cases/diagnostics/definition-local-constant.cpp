/* cf-test
purpose = "Check a constexpr long with a value-dependent initializer."
clauses = ["temp.dep.expr"]
mode = "diagnose"
code = "E.lookup.name"
*/
template<class T> int run(T arg, int n) {
  constexpr long v = sizeof(T);
  return unknown(v); // cf-fail
}
int main() { return 42; }
