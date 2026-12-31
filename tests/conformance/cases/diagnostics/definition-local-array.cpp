/* cf-test
purpose = "Preserve non-dependent array bounds."
clauses = ["temp.dep.expr"]
mode = "diagnose"
code = "E.lookup.name"
*/
template<class T> int run(T t, int n) {
  int v[2][3]{};
  return missing(v); // cf-fail
  return 0;
}
int main() { return 42; }
