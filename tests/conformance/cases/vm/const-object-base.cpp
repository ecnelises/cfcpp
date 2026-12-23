/* cf-test
purpose = "A base subobject of a const object retains its non-mutable member protection."
clauses = ["dcl.type.cv","expr.const.cast"]
mode = "vm-ub"
code = "E.vm.ub.const"
*/
struct B {
  int x;
  mutable int y;
};
struct D : B {};
int main() {
  const D d{};
  d.y = 3;
  auto p = const_cast<B *>(static_cast<const B *>(&d));
  p->x = 42; // cf-fail
  return p->x;
}
