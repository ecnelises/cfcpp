/* cf-test
purpose = "Distinguish new allocations at the same address after release."
clauses = ["mem.res.monotonic.buffer.mem","basic.life"]
mode = "vm-ub"
code = "E.vm.ub.lifetime"
*/
#include <memory>
#include <memory_resource>
namespace p = std::pmr;
int main() {
  alignas(16) unsigned char data[128];
  p::monotonic_buffer_resource m(data, 128);
  auto a = static_cast<int *>(m.allocate(4, 4));
  std::construct_at(a, 41);
  m.release();
  auto b = static_cast<int *>(m.allocate(4, 4));
  std::construct_at(b, 42);
  return *a; // cf-fail
}
