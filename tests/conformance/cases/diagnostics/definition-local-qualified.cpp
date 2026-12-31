/* cf-test
purpose = "Check a const volatile unsigned local."
clauses = ["temp.dep.expr"]
mode = "diagnose"
code = "E.lookup.name"
*/
template<class T> int run(T arg, int n) {
  const volatile unsigned v = sizeof(T);
  return unknown(v); // cf-fail
}
int main() { return 42; }
