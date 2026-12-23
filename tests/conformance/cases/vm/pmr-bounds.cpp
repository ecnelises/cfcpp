/* cf-test
purpose = "Limit each monotonic allocation to its own bytes."
clauses = ["mem.res.monotonic.buffer.mem","expr.add"]
mode = "vm-ub"
code = "E.vm.ub.bounds"
*/
#include <memory>
#include <memory_resource>
namespace p = std::pmr;
int main() {
  alignas(16) unsigned char data[128];
  p::monotonic_buffer_resource m(data, 128);
  auto a = static_cast<unsigned char *>(m.allocate(4, 1));
  a[4] = 1; // cf-fail
}
