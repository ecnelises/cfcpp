/* cf-test
purpose = "Starting an unrelated object's lifetime in part of an allocation invalidates an earlier pointer."
clauses = ["basic.life", "obj.lifetime", "ptr.launder"]
mode = "vm-ub"
code = "E.vm.ub.lifetime"
years = [23, 26]
*/
#include <new>
#include <memory>
struct X { int n; };
struct Y { int m; };
int main() {
  alignas(X) unsigned char pool[3*sizeof(X)];
  auto p = new (pool + sizeof(X)) X{42};
  std::start_lifetime_as<Y>(p);
  return p->n; // cf-fail
}
