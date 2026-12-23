/* cf-test
purpose = "Distinguish a live but uninitialized slot within an explicitly created array."
clauses = ["basic.memobj","obj.lifetime","expr.new","basic.indet"]
mode = "vm-erroneous"
years = [26]
code = "E.vm.erroneous.uninitialized"
*/
#include <memory>
#include <new>
union X {
  int i;
  int a[4];
};
int main() {
  X x;
  std::start_lifetime(x.a);
  new (&x.a[1]) int;
  x.a[2] = 42;
  return x.a[1]; // cf-fail
}
