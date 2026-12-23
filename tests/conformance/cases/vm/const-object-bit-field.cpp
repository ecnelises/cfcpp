/* cf-test
purpose = "Sharing the storage unit of a mutable field does not unlock other bits."
clauses = ["dcl.type.cv","expr.const.cast"]
mode = "vm-ub"
code = "E.vm.ub.const"
*/
struct B {
  unsigned x : 3;
  mutable unsigned y : 5;
};
int main() {
  const B b{0, 3};
  b.y = 31;
  const_cast<B &>(b).x = 3; // cf-fail
  return 0;
}
