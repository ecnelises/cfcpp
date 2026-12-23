/* cf-test
purpose = "Starting an array explicitly and assigning one element leave its sibling inactive."
clauses = ["basic.memobj","obj.lifetime"]
mode = "vm-ub"
years = [26]
code = "E.vm.ub.lifetime"
*/
#include <memory>
#include <new>
union X {
  int i;
  int a[4];
};
int main() {
  X x{.i = 1};
  std::start_lifetime(x.a);
  x.a[2] = 42;
  return x.a[1]; // cf-fail
}
