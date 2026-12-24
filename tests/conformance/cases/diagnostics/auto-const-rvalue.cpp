/* cf-test
purpose = "An rvalue reference to const auto cannot bind directly to an lvalue."
clauses = ["dcl.type.auto.deduct", "dcl.spec.auto"]
mode = "diagnose"
code = "E.type.reference"
*/
int main() {
  int value = 42;
  const auto &&r = value; // cf-fail
}
