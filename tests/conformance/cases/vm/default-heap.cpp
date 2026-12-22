/* cf-test
purpose = "The scalar member of a dynamically allocated default-initialized class retains indeterminate bytes."
clauses = ["basic.indet","dcl.init"]
mode = "vm-ub"
code = "E.vm.ub.uninitialized"
*/
struct X {
  int n;
};
int main() {
  X *x = new X;
  return x->n; // cf-fail
}
