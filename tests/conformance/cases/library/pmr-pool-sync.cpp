/* cf-test
purpose = "Access an int in a synchronized pool then release its storage."
clauses = ["mem.res.pool.mem","mem.res.pool.ctor"]
mode = "run"
result = 42
hosted = true
*/
#include <memory_resource>
namespace p = std::pmr;
int main() {
  p::synchronized_pool_resource r;
  auto x = r.allocate(4, 4);
  auto a = std::construct_at(static_cast<int *>(x), 42);
  int n = *a;
  r.deallocate(x, 4, 4);
  r.release();
  return n;
}
