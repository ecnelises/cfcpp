/* cf-test
purpose = "Reject a function colliding with the typedef introduced by a class definition."
clauses = ["basic.lookup.elab", "dcl.typedef"]
mode = "diagnose"
code = "E.decl.block"
*/
int main() {
  typedef struct S {
  } S;
  int S(int); // cf-fail
  return 42;
}
