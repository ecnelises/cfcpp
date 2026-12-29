/* cf-test
purpose = "A local tag is unavailable at namespace scope."
clauses = ["dcl.type.elab"]
mode = "diagnose"
code = "E.lookup.type"
*/
int f() {
  struct A {
    struct S *p;
  };
  return 42;
}
S *p; // cf-fail
int main() { return 42; }
