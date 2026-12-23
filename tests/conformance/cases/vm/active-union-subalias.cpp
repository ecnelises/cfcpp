/* cf-test
purpose = "Pointer arithmetic followed by dereference is outside the subscript creation rule"
clauses = ["class.union","basic.life","expr.sub"]
mode = "vm-ub"
code = "E.vm.ub.union"
*/
union X {
  int j;
  int a[4];
};
int main() {
  X x{.j = 1};
  *(x.a + 1) = 42; // cf-fail
  return 42;
}
