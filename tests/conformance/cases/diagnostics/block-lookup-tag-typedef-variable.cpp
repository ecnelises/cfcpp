/* cf-test
purpose = "Recognize a typedef-name even when its tag has the same spelling."
clauses = ["basic.lookup.elab"]
mode = "diagnose"
code = "E.decl.redefinition"
*/
int main() {
  typedef struct S {
  } S;
  int S = 0; // cf-fail
  return 42;
}
