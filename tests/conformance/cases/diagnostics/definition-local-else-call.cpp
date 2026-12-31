/* cf-test
purpose = "Keep the fixed init-statement variable through else."
clauses = ["basic.scope.block", "stmt.if"]
mode = "diagnose"
code = "E.lookup.name"
*/
template<class T> int run(T t, int n) {
  if (int v = 1; false) {
  } else
    return missing(v); // cf-fail
  return 0;
}
int main() { return 42; }
