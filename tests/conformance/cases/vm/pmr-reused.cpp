/* cf-test
purpose = "Reject an expired pointer after reallocation in the same pool."
clauses = ["mem.res.pool.mem","basic.life"]
mode = "vm-ub"
code = "E.vm.ub.lifetime"
*/
#include <memory>
#include <memory_resource>
namespace p = std::pmr;
int main() {
  p::unsynchronized_pool_resource r;
  auto a = static_cast<int *>(r.allocate(4, 4));
  r.deallocate(a, 4, 4);
  auto b = static_cast<int *>(r.allocate(4, 4));
  std::construct_at(b, 42);
  return *a; // cf-fail
}
