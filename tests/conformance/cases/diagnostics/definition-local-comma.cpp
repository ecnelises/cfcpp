/* cf-test
purpose = "Track a pointer declared after a scalar."
clauses = ["temp.dep.expr"]
mode = "diagnose"
code = "E.lookup.name"
*/
template<class T> int run(T arg, int n) {
  int a = 1, *v = &a;
  return unknown(v); // cf-fail
}
int main() { return 42; }
