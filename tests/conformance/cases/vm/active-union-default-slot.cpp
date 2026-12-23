/* cf-test
purpose = "A live default-initialized scalar slot has erroneous bytes in automatic storage."
clauses = ["class.union","basic.memobj","basic.indet","expr.new"]
mode = "vm-erroneous"
years = [26]
code = "E.vm.erroneous.uninitialized"
*/
#include <new>
union X {
  int j;
  int a[4];
};
int main() {
  X x{.j = 1};
  x.a[2] = 42;
  new (&x.a[1]) int;
  return x.a[1]; // cf-fail
}
