/* cf-test
purpose = "Immutable members remain frozen beside a mutable member."
clauses = ["dcl.type.cv","expr.const.cast"]
mode = "vm-ub"
code = "E.vm.ub.const"
*/
struct X {
  int n;
  mutable int c;
};
constexpr X x{42, 0};
int main() {
  x.c = 3;
  const_cast<X &>(x).n = 0; // cf-fail
  return x.c;
}
