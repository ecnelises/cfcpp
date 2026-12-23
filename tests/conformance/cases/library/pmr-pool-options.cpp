/* cf-test
purpose = "Check adjusted options and the upstream identity."
clauses = ["mem.res.pool.options","mem.res.pool.mem","mem.res.pool.ctor"]
mode = "run"
result = 42
hosted = true
*/
#include <memory_resource>
namespace p = std::pmr;
int main() {
  p::pool_options x{3, 129};
  p::unsynchronized_pool_resource r(x);
  auto v = r.options();
  // The observer may report rounded sizes at an unspecified granularity.
  return v.max_blocks_per_chunk != 0 && v.largest_required_pool_block != 0 &&
                 r.upstream_resource() == p::get_default_resource()
             ? 42
             : 1;
}
