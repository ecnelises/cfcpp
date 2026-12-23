/* cf-test
purpose = "Prefer a complete declaration even if it redeclares a local name."
clauses = ["stmt.ambig"]
mode = "diagnose"
code = "E.decl.redefinition"
*/
struct T { T(int = 0); };
int main() {
  int x = 40;
  T(x), count = x + 2; // cf-fail
}
