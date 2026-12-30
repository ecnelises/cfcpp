/* cf-test
purpose = "Validate the explicit result type of an ordinary lambda inside a discarded branch."
clauses = ["dcl.spec.auto", "expr.prim.lambda"]
mode = "diagnose"
code = "E.type.conversion"
*/
int main() {
  if constexpr (false) {
    auto l = []() -> int { return "x"; }; // cf-fail
  }
  return 42;
}
