/* cf-test
purpose = "Diagnose destroying the wrapper twice after its union member has ended"
clauses = ["class.union", "basic.life", "specialized.destroy"]
mode = "vm-ub"
code = "E.vm.ub.lifetime"
*/
#include <memory>
struct X {
  int n;
};
union U {
  X x;
  int i;
};
struct Y {
  U u;
};
int main() {
  Y y{U{X{42}}};
  std::destroy_at(&y.u.x);
  std::destroy_at(&y);
  std::destroy_at(&y); // cf-fail
  return 0;
}
