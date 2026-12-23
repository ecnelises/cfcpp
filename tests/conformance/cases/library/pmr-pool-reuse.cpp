/* cf-test
purpose = "Repeat placement construction and destruction in pooled storage."
clauses = ["mem.res.pool.mem","mem.res.pool.ctor"]
mode = "run"
result = 42
hosted = true
*/
#include <memory_resource>
namespace p = std::pmr;
int main() {
  p::unsynchronized_pool_resource r;
  for (int i = 0; i < 30; ++i) {
    auto x = r.allocate(8, 4);
    int *p = std::construct_at(static_cast<int *>(x), 42);
    if (*p != 42)
      return 1;
    std::destroy_at(p);
    r.deallocate(x, 8, 4);
  }
  return 42;
}
