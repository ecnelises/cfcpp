/* cf-test
purpose = "Leave the subobjects inactive after starting a union member aggregate."
clauses = ["basic.memobj","obj.lifetime"]
mode = "vm-ub"
code = "E.vm.ub.lifetime"
years = [26]
*/
#include <memory>
#include <new>
#include <type_traits>
struct X {
  int a, b;
};
struct Pair {
  X x, y;
};
union U {
  int i;
  Pair p;
};
int main() {
  U u{42};
  std::start_lifetime(u.p);
  return u.p.x.a; // cf-fail
}
