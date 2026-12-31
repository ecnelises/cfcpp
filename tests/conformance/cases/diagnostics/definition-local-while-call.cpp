/* cf-test
purpose = "Use a fixed while condition variable."
clauses = ["basic.scope.block", "stmt.while"]
mode = "diagnose"
code = "E.lookup.name"
*/
template<class T> int run(T t, int n) {
  while (int v = 1) {
    return missing(v); // cf-fail
  }
  return 0;
}
int main() { return 42; }
