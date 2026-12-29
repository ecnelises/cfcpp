/* cf-test
purpose = "Reject a qualified name for a non-class type."
clauses = ["dcl.type.elab"]
mode = "diagnose"
code = "E.sema"
*/
struct B {
  using Z = int;
};
struct A {
  struct B::Z *p; // cf-fail
};
int main() { return 42; }
