/* cf-test
purpose = "Hold two distinct small allocations of one size class."
clauses = ["mem.res.pool.mem","mem.res.pool.ctor"]
mode = "run"
result = 42
hosted = true
*/
#include <memory_resource>
namespace p = std::pmr;
int main() {
  p::unsynchronized_pool_resource r;
  auto x = r.allocate(7, 8);
  auto y = r.allocate(7, 8);
  auto n = x != y ? 42 : 1;
  r.deallocate(y, 7, 8);
  r.deallocate(x, 7, 8);
  return n;
}
