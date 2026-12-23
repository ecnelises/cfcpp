/* cf-test
purpose = "Grow a polymorphic vector across several pool classes."
clauses = ["mem.res.pool.mem","mem.res.pool.ctor"]
mode = "run"
result = 42
hosted = true
*/
#include <memory_resource>
namespace p = std::pmr;
#include <vector>
int main() {
  p::unsynchronized_pool_resource r;
  p::vector<int> v(&r);
  for (int i = 0; i < 100; ++i)
    v.push_back(i);
  return v[42];
}
