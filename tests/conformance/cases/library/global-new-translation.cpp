/* cf-test
purpose = "Use a replacement defined in a different translation unit."
clauses = ["new.delete.single","basic.def.odr"]
mode = "run"
result = 42
units = ["units/replace-new.cc"]
hosted = true
*/
#include <new>
extern int allocations;
int main() {
  int old = allocations;
  auto p = ::operator new(sizeof(int));
  ::operator delete(p);
  return allocations - old == 2 ? 42 : 1;
}
