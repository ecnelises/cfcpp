/* cf-test
purpose = "Reset the member pointer context for the next declarator."
clauses = ["temp.dep.expr"]
mode = "diagnose"
code = "E.lookup.name"
*/
template<class T> int run(T t, int n) {
  int T::*a = &T::n, v = 1;
  return missing(v); // cf-fail
  return 0;
}
int main() { return 42; }
