/* cf-test
purpose = "A previous object pointer cannot read an unrelated explicitly created object."
clauses = ["ptr.launder", "basic.life", "obj.lifetime"]
mode = "vm-ub"
code = "E.vm.ub.lifetime"
years = [23, 26]
*/
#include <memory>
#include <new>
struct X { int n; };
struct Y { int m; };
int main() {
  X first{42};
  auto old = &first;
  std::start_lifetime_as<Y>(old);
  return old->n; // cf-fail
}
