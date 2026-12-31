/* cf-test
purpose = "Permit ordinary type lookup after aliasing a tag to itself."
clauses = ["basic.lookup.elab"]
mode = "run"
result = 42
*/
int main() {
  struct S {};
  using S = S;
  S *p;
  return 42;
}
