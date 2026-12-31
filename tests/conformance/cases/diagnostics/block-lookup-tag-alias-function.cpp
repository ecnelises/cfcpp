/* cf-test
purpose = "Reject a function following a type alias that repeats the tag name."
clauses = ["basic.lookup.elab"]
mode = "diagnose"
code = "E.decl.block"
*/
int main() {
  struct S {};
  using S = S;
  int S(int); // cf-fail
  return 42;
}
