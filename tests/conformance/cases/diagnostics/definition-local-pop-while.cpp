/* cf-test
purpose = "Restore the scalar after a while statement."
clauses = ["basic.scope.block"]
mode = "diagnose"
code = "E.lookup.name"
*/
template<class T> int run(T t, int n) {
  int v = 42;
  while (T v = t)
    break;
  return missing(v); // cf-fail
  return 0;
}
int main() { return 42; }
