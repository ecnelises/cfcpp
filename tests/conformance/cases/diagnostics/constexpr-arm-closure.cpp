/* cf-test
purpose = "Check a discarded statement inside a non-generic closure."
clauses = ["stmt.if", "expr.prim.lambda.closure"]
mode = "diagnose"
code = "E.lookup.name"
*/
int main() {
  auto f = []() {
    if constexpr (false) {
      return missing; // cf-fail
    }
    return 42;
  };
  return f();
}
