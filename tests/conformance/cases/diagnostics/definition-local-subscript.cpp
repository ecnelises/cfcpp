/* cf-test
purpose = "Resolve a fixed array element with a literal index."
clauses = ["temp.dep.expr"]
mode = "diagnose"
code = "E.lookup.name"
*/
template<class T> int run(T t, int n) {
  int v[2]{};
  return missing(v[0]); // cf-fail
  return 0;
}
int main() { return 42; }
