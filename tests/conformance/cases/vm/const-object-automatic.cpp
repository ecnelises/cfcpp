/* cf-test
purpose = "Casting a const class away cannot make its data member writable."
clauses = ["dcl.type.cv","expr.const.cast"]
mode = "vm-ub"
code = "E.vm.ub.const"
*/
struct X {
  int n;
};
int main() {
  const X x{42};
  const_cast<X &>(x).n = 1; // cf-fail
  return x.n;
}
