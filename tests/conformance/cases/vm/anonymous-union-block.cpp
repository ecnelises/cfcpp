/* cf-test
purpose = "Check activity of anonymous union variables at block scope."
clauses = ["class.union.anon","class.union"]
mode = "vm-ub"
code = "E.vm.ub.union"
*/
int main() {
  union {
    int a;
    int b;
  };
  a = 42;
  return b; // cf-fail
}
