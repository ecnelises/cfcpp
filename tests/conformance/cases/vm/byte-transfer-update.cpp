/* cf-test
purpose = "Increment performs an integral promotion before writing."
clauses = ["basic.indet", "expr.pre.incr"]
mode = "vm-ub"
code = "E.vm.ub.uninitialized"
[cxx26]
mode = "vm-erroneous"
code = "E.vm.erroneous.uninitialized"
*/
int main() {
  unsigned char x;
  ++x; // cf-fail
  return 42;
}
