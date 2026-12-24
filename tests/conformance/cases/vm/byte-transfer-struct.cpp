/* cf-test
purpose = "Expose the stored byte state only when a field is converted."
clauses = ["basic.indet", "dcl.init.aggr"]
mode = "vm-ub"
code = "E.vm.ub.uninitialized"
[cxx26]
mode = "vm-erroneous"
code = "E.vm.erroneous.uninitialized"
*/
struct S {
  unsigned char c;
};
int main() {
  unsigned char x;
  S s{x};
  return s.c; // cf-fail
}
