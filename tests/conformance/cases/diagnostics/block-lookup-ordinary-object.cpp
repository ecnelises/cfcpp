/* cf-test
purpose = "Do not find a hidden class through ordinary lookup."
clauses = ["basic.lookup.elab"]
mode = "diagnose"
code = "E.lookup.name"
*/
int main() {
  struct S {};
  int S = 0;
  S *p; // cf-fail
  return 42;
}
