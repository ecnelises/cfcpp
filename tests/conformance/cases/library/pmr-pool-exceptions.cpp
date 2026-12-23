/* cf-test
purpose = "Unwind or retry when a synchronized pool has a throwing upstream."
clauses = ["mem.res.pool.mem","mem.res.pool.ctor"]
mode = "run"
result = 42
hosted = true
*/
#include <memory_resource>
namespace p = std::pmr;
int main() {
  int n = 0;
  try {
    p::synchronized_pool_resource r(p::null_memory_resource());
    for (int i = 0; i < 2; ++i)
      try {
        auto a = r.allocate(4);
      } catch (std::bad_alloc &) {
        n += 21;
      }
  } catch (...) {
    return 42;
  }
  return n;
}
