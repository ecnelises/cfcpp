/* cf-test
purpose = "See the fixed local inside nested parentheses."
clauses = ["temp.dep.expr"]
mode = "diagnose"
code = "E.lookup.name"
*/
template<class T> int run(T arg, int n) {
  int v = 0;
  return unknown(((v))); // cf-fail
}
int main() { return 42; }
