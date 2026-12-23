/* cf-test
purpose = "Return direct allocations and release outstanding oversized requests."
clauses = ["mem.res.pool.mem","mem.res.pool.ctor"]
mode = "run"
result = 42
hosted = true
*/
#include <memory_resource>
namespace p = std::pmr;
int main() {
  p::pool_options o{4, 32};
  p::unsynchronized_pool_resource r(o);
  auto a = r.allocate(10000, 64);
  auto b = r.allocate(20000, 32);
  r.deallocate(a, 10000, 64);
  r.release();
  return 42;
}
