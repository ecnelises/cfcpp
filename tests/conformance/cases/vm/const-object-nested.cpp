/* cf-test
purpose = "Writes into a nested const subobject trap even after updating its mutable sibling."
clauses = ["dcl.type.cv","expr.const.cast"]
mode = "vm-ub"
code = "E.vm.ub.const"
*/
struct X {
  int x;
  mutable int y;
};
struct D {
  X a[2];
};
int main() {
  const D d{};
  d.a[1].y = 2;
  const_cast<X &>(d.a[1]).x = 1; // cf-fail
  return 0;
}
