/* cf-test
purpose = "Check a call on two fixed locals."
clauses = ["temp.dep.expr"]
mode = "diagnose"
code = "E.lookup.name"
*/
template<class T> int run(T arg, int n) {
  int v = 1;
  int w = 2;
  return unknown(w, v); // cf-fail
}
int main() { return 42; }
