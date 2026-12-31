/* cf-test
purpose = "Fix an integer local's type independently of its initializer."
clauses = ["temp.dep.expr"]
mode = "diagnose"
code = "E.lookup.name"
*/
template<class T> int run(T arg, int n) {
  int v = arg;
  return unknown(v); // cf-fail
}
int main() { return 42; }
