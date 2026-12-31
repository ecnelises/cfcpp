/* cf-test
purpose = "Recognize a double initialized by a dependent conversion."
clauses = ["temp.dep.expr"]
mode = "diagnose"
code = "E.lookup.name"
*/
template<class T> int run(T arg, int n) {
  double v = arg;
  return unknown(v); // cf-fail
}
int main() { return 42; }
