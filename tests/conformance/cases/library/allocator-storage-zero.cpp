/* cf-test
purpose = "Handle the result of a zero-count allocation."
clauses = ["allocator.members","new.delete.single"]
mode = "run"
result = 42
hosted = true
*/
#include <memory>
#include <cstdlib>
int main() {
  std::allocator<int> a;
  auto p = a.allocate(0);
  a.deallocate(p, 0);
  return 42;
}
