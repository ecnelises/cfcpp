/* cf-test
purpose = "Check braced initialization of an explicitly specified result type."
clauses = ["dcl.spec.auto", "dcl.init.list"]
mode = "diagnose"
code = "E.sema"
*/
int main() {
  int v = 42;
  if constexpr (false) {
    return {1, 2}; // cf-fail
  }
  return v;
}
