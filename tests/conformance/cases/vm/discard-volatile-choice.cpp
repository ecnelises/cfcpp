/* cf-test
purpose = "A discarded volatile glvalue still performs an lvalue-to-rvalue conversion for this built-in expression."
clauses = ["expr.context", "basic.indet"]
mode = "vm-ub"
code = "E.vm.ub.uninitialized"
[cxx26]
mode = "vm-erroneous"
code = "E.vm.erroneous.uninitialized"
*/
int main() {
  volatile int x;
  volatile int y = 42;
  volatile int *p = &x;
  (void)(true ? x : y); // cf-fail
  return 42;
}
