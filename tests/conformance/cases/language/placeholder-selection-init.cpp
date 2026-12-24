/* cf-test
purpose = "Use the hidden decision object despite ambiguous lookup."
clauses = ["basic.scope.scope", "stmt.if"]
mode = "run"
result = 42
years = [26]
*/
int main() {
  if (int _ = 0; int _ = 1)
    return 42;
  return 1;
}
