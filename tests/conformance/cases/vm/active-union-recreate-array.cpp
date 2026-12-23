/* cf-test
purpose = "Do not resurrect old sibling lifetimes when switching back to an array."
clauses = ["class.union","basic.memobj"]
mode = "vm-ub"
years = [26]
code = "E.vm.ub.lifetime"
*/
union X {
  int i;
  int a[4];
};
int main() {
  X x{.a = {1, 2, 3, 4}};
  x.i = 4;
  x.a[2] = 42;
  return x.a[3]; // cf-fail
}
