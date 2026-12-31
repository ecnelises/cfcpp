/* cf-test
purpose = "Check a call mixing a fixed local and a fixed parameter."
clauses = ["temp.dep.expr"]
mode = "diagnose"
code = "E.lookup.name"
*/
template<class T> int run(T arg, int n) {
  int v = 21;
  return unknown(v, n); // cf-fail
}
int main() { return 42; }
