/* cf-test
purpose = "An automatic object of unrelated type is not a valid target at the same address."
clauses = ["ptr.launder", "basic.life"]
mode = "vm-ub"
code = "E.vm.ub.lifetime"
*/
#include <new>
struct X { int n; };
struct Y { int m; };
int main() {
  X x{42};
  (void)std::launder(reinterpret_cast<Y*>(&x)); // cf-fail
}
