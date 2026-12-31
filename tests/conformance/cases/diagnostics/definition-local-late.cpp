/* cf-test
purpose = "Do not find a later namespace declaration for an ordinary call."
clauses = ["temp.dep.expr", "temp.res"]
mode = "diagnose"
code = "E.lookup.name"
*/
template<class T> int run(T arg, int n) {
  int v = 1;
  return unknown(v); // cf-fail
}
int unknown(int) { return 42; }
int main() { return 42; }
