/* cf-test
purpose = "Detect an alias repeating an enum tag before a block function."
clauses = ["basic.lookup.elab"]
mode = "diagnose"
code = "E.decl.block"
*/
int main() {
  enum S { ok };
  using S = S;
  int S(int); // cf-fail
  return 42;
}
