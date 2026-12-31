/* cf-test
purpose = "Reject binding a non-const reference to a void prvalue."
clauses = ["expr.type.conv", "dcl.init.ref"]
mode = "diagnose"
code = "E.sema"
*/
int main() {
  auto &v = void(); // cf-fail
  return 42;
}
