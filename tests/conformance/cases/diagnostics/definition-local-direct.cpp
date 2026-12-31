/* cf-test
purpose = "Distinguish direct initialization from a function declaration."
clauses = ["temp.dep.expr"]
mode = "diagnose"
code = "E.lookup.name"
*/
template<class T> int run(T arg, int n) {
  int v(1);
  return unknown(v); // cf-fail
}
int main() { return 42; }
