/* cf-test
purpose = "Implicit array member creation does not initialize untouched array elements"
clauses = ["class.union","basic.life","basic.indet"]
mode = "vm-ub"
code = "E.vm.ub.uninitialized"
[cxx26]
mode = "vm-erroneous"
code = "E.vm.erroneous.uninitialized"
*/
union X {
  int j;
  int a[4];
};
int main() {
  X x{.j = 1};
  x.a[2] = 42;
  return x.a[0]; // cf-fail
}
