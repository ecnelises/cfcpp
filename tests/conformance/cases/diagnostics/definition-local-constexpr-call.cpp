/* cf-test
purpose = "Check a fixed init-statement variable in a constexpr selection."
clauses = ["basic.scope.block", "stmt.if"]
mode = "diagnose"
code = "E.lookup.name"
*/
template<class T> int run(T t, int n) {
  if constexpr (int v = 0; true)
    return missing(v); // cf-fail
  return 0;
}
int main() { return 42; }
