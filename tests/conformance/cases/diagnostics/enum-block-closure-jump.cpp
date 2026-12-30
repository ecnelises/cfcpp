/* cf-test
purpose = "A lambda cannot jump to an enclosing function label."
clauses = ["stmt.label", "expr.prim.lambda"]
mode = "diagnose"
code = "E.jump"
*/
int main() {
outer:
  return []() {
    goto outer; // cf-fail
    return 42;
  }();
}
