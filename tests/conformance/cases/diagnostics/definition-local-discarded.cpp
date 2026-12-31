/* cf-test
purpose = "Diagnose a non-dependent call in a discarded branch."
clauses = ["temp.dep.expr", "stmt.if"]
mode = "diagnose"
code = "E.lookup.name"
*/
template<class T> int run(T arg, int n) {
  int v = 0;
  if constexpr (false) {
    return unknown(v); // cf-fail
  }
  return 42;
}
int main() { return 42; }
