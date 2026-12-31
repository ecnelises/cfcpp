/* cf-test
purpose = "Keep the first declarator independent of a following member pointer."
clauses = ["temp.dep.expr"]
mode = "diagnose"
code = "E.lookup.name"
*/
template<class T> int run(T t, int n) {
  int v = 42, T::*p = &T::n;
  return missing(v); // cf-fail
  return 0;
}
int main() { return 42; }
