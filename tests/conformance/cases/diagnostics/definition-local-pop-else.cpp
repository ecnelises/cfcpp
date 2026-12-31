/* cf-test
purpose = "Restore the scalar after an else branch."
clauses = ["basic.scope.block"]
mode = "diagnose"
code = "E.lookup.name"
*/
template<class T> int run(T t, int n) {
  int v = 42;
  if (T v = t; false) {
  } else {
  }
  return missing(v); // cf-fail
  return 0;
}
int main() { return 42; }
