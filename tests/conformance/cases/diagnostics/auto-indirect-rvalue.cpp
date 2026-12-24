/* cf-test
purpose = "A pointer declarator prevents a forwarding reference from forming."
clauses = ["dcl.type.auto.deduct", "dcl.spec.auto"]
mode = "diagnose"
code = "E.type.reference"
*/
int main() {
  int value = 42;
  int *p = &value;
  auto *&&r = p; // cf-fail
}
