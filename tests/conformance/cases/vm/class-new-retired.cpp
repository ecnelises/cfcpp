/* cf-test
purpose = "End an object lifetime when a class-specific delete retains arena storage."
clauses = ["expr.delete","basic.life"]
mode = "vm-ub"
code = "E.vm.ub.lifetime"
*/
#include <new>
#include <cstdlib>
alignas(16) unsigned char storage[32];
struct S {
  int v;
  void *operator new(std::size_t) { return storage; }
  void operator delete(void *) {}
};
int main() {
  auto p = new S{42};
  delete p;
  return p->v; // cf-fail
}
