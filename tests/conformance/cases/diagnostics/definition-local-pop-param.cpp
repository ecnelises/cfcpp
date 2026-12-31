/* cf-test
purpose = "Restore the fixed function parameter after selection."
clauses = ["basic.scope.block"]
mode = "diagnose"
code = "E.lookup.name"
*/
template<class T> int run(T t, int n) {
  if (T n = t; false) {
  }
  return missing(n); // cf-fail
  return 0;
}
int main() { return 42; }
