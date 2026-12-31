/* cf-test
purpose = "Keep a fixed init-statement binding through a switch label."
clauses = ["basic.scope.block", "stmt.switch"]
mode = "diagnose"
code = "E.lookup.name"
*/
template<class T> int run(T t, int n) {
  switch (int v = 1; v) {
  default:
    return missing(v); // cf-fail
  }
  return 0;
}
int main() { return 42; }
