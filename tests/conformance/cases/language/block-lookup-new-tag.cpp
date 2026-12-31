/* cf-test
purpose = "Use the type introduced within the alias declaration."
clauses = ["basic.lookup.elab"]
mode = "run"
result = 42
*/
int main() {
  using S = struct S;
  S *p;
  return 42;
}
