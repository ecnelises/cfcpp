/* cf-test
purpose = "Check a const integer initialized with a dependent size expression."
clauses = ["temp.dep.expr"]
mode = "diagnose"
code = "E.lookup.name"
*/
template<class T> int run(T arg, int n) {
  const int v = sizeof(T);
  return unknown(v); // cf-fail
}
int main() { return 42; }
