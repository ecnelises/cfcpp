/* cf-test
purpose = "Recognize a cv-qualified pointer declarator."
clauses = ["temp.dep.expr"]
mode = "diagnose"
code = "E.lookup.name"
*/
template<class T> int run(T arg, int n) {
  int *const v = nullptr;
  return unknown(v); // cf-fail
}
int main() { return 42; }
