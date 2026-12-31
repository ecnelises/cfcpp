/* cf-test
purpose = "Check a call using a for condition variable."
clauses = ["basic.scope.block", "stmt.for"]
mode = "diagnose"
code = "E.lookup.name"
*/
template<class T> int run(T t, int n) {
  for (; int v = 1;)
    return missing(v); // cf-fail
  return 0;
}
int main() { return 42; }
