/* cf-test
purpose = "Diagnose a call through a static local's value."
clauses = ["temp.dep.expr"]
mode = "diagnose"
code = "E.lookup.name"
*/
template<class T> int run(T arg, int n) {
  static int v;
  return unknown(v); // cf-fail
}
int main() { return 42; }
