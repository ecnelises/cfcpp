/* cf-test
purpose = "Casting through a pointer parameter must preserve the original object's constness."
clauses = ["dcl.type.cv","expr.const.cast"]
mode = "vm-ub"
code = "E.vm.ub.const"
*/
struct X {
  int key;
  mutable int reads;
};
void write(X *p) { p->key = 0; } // cf-fail
int main() {
  const X x{42, 0};
  ++x.reads;
  write(const_cast<X *>(&x));
  return 0;
}
