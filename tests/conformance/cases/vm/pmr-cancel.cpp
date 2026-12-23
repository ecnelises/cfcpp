/* cf-test
purpose = "Reject accesses after deallocation despite retained upstream storage."
clauses = ["mem.res.public","basic.life"]
mode = "vm-ub"
code = "E.vm.ub.lifetime"
*/
#include <memory>
#include <memory_resource>
namespace p = std::pmr;
int main() {
  p::monotonic_buffer_resource m;
  auto a = static_cast<int *>(m.allocate(4, 4));
  std::construct_at(a, 42);
  m.deallocate(a, 4, 4);
  return *a; // cf-fail
}
