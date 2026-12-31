/* cf-test
purpose = "Check a reference to a fixed local."
clauses = ["temp.dep.expr"]
mode = "diagnose"
code = "E.lookup.name"
*/
template<class T> int run(T arg, int n) {
  int x = 42;
  int &v = x;
  return unknown(v); // cf-fail
}
int main() { return 42; }
