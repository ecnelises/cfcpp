/* cf-test
purpose = "A stand-alone forward declaration introduces a distinct local class."
clauses = ["dcl.type.elab"]
mode = "diagnose"
code = "E.type.conversion"
*/
int main() {
  struct S *x = nullptr;
  {
    struct S;
    struct S *p = nullptr;
    x = p; // cf-fail
  }
  return 42;
}
