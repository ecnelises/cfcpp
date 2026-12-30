/* cf-test
purpose = "Keep a block enumerator hidden after the block ends."
clauses = ["stmt.label", "basic.scope.block"]
mode = "diagnose"
code = "E.lookup.name"
*/
int main() {
  {
    enum : unsigned { A = 42 };
  }
  return A; // cf-fail
}
