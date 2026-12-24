/* cf-test
purpose = "Reject repeated local placeholders before C++26."
clauses = ["basic.scope"]
mode = "diagnose"
code = "E.decl.redefinition"
years = [20, 23]
*/
int main() {
  int _ = 1;
  int _ = 2; // cf-fail
}
