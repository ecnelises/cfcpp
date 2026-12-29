/* cf-test
purpose = "End the binding on leaving its declaring block."
clauses = ["dcl.type.elab"]
mode = "diagnose"
code = "E.lookup.name"
*/
int main() {
  {
    struct B {
      struct A *ptr;
    };
  }
  A *ptr = nullptr; // cf-fail
  return 42;
}
