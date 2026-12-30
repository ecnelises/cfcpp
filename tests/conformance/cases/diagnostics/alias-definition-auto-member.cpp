/* cf-test
purpose = "Reject a member alias with an unresolved placeholder."
clauses = ["dcl.typedef", "dcl.spec.auto"]
mode = "diagnose"
code = "E.alias.placeholder"
*/
struct X {
  using Y = auto; // cf-fail
};
int main() { return 42; }
