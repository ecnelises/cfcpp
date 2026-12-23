/* cf-test
purpose = "Detect conflicts with earlier variables in a block."
clauses = ["class.union.anon"]
mode = "diagnose"
code = "E.decl.redefinition"
*/
int main() {
  int x = 3;
  union {
    int x; // cf-fail
    int y;
  };
  return x;
}
