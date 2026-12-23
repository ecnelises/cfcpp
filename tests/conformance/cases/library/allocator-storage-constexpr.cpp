/* cf-test
purpose = "Create two objects in an allocation with a gap during constant evaluation."
clauses = ["allocator.members","expr.const"]
mode = "run"
result = 42
hosted = true
*/
#include <memory>
#include <cstdlib>
constexpr int test() {
  std::allocator<int> a;
  int *p = a.allocate(3);
  std::construct_at(p, 40);
  std::construct_at(p + 2, 2);
  int n = p[0] + p[2];
  std::destroy_at(p);
  std::destroy_at(p + 2);
  a.deallocate(p, 3);
  return n;
}
static_assert(test() == 42);
int main() { return test(); }
