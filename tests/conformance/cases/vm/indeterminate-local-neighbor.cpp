/* cf-test
purpose = "Limit a declarator attribute to its own variable."
clauses = ["basic.indet", "dcl.attr.indet"]
years = [26]
mode = "vm-erroneous"
code = "E.vm.erroneous.uninitialized"
*/
int main() {
  int x [[indeterminate]], y;
  return y; // cf-fail
}
