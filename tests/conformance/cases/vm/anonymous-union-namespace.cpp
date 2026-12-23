/* cf-test
purpose = "Check activity of a static anonymous union at namespace scope."
clauses = ["class.union.anon","class.union"]
mode = "vm-ub"
code = "E.vm.ub.union"
*/
static union {
  int a;
  int b;
};
int main() {
  b = 42;
  return a; // cf-fail
}
