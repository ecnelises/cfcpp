/* cf-test
purpose = "Recognize bool despite a dependent conversion."
clauses = ["temp.dep.expr"]
mode = "diagnose"
code = "E.lookup.name"
*/
template<class T> int run(T arg, int n) {
  bool v = arg;
  return unknown(v); // cf-fail
}
int main() { return 42; }
