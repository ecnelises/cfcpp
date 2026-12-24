/* cf-test
purpose = "Reject a read through a pointer to a destroyed union member"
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
  auto p = &y.u.x;
  std::destroy_at(p);
  return p->n; // cf-fail
}
