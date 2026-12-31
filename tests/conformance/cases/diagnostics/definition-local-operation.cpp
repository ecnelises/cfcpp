/* cf-test
purpose = "Keep an arithmetic expression on a fixed local non-dependent."
clauses = ["temp.dep.expr"]
mode = "diagnose"
code = "E.lookup.name"
*/
template<class T> int run(T arg, int n) {
  int v = 0;
  return unknown(v + 1); // cf-fail
}
int main() { return 42; }
