/* cf-test
purpose = "Begin an aggregate lifetime in allocator storage then construct a member."
clauses = ["obj.lifetime","basic.memobj"]
mode = "run"
result = 42
hosted = true
years = [26]
reference_requires = {__cpp_lib_start_lifetime = 202603}
*/
#include <memory>
#include <new>
#include <type_traits>
struct X {
  int i;
};
int main() {
  std::allocator<X> a;
  X *p = a.allocate(1);
  std::start_lifetime(*p);
  std::construct_at(&p->i, 42);
  int x = p->i;
  a.deallocate(p, 1);
  return x;
}
