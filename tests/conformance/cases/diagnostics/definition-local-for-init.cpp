/* cf-test
purpose = "Check a call using a for-init variable."
clauses = ["basic.scope.block", "stmt.for"]
mode = "diagnose"
code = "E.lookup.name"
*/
template<class T> int run(T t, int n) {
  for (int v = 0; v < 1; v++)
    return missing(v); // cf-fail
  return 0;
}
int main() { return 42; }
