/* cf-test
purpose = "decltype(auto) cannot be qualified by nested pointer operators."
clauses = ["dcl.type.auto.deduct", "dcl.spec.auto"]
mode = "diagnose"
code = "E.deduction.decltype"
*/
int main() {
  int n = 42;
  int *p = &n;
  decltype(auto) **q = &p; // cf-fail
}
