/* cf-test
purpose = "Align successive allocations within a partially aligned external buffer."
clauses = ["mem.res.monotonic.buffer","mem.res.monotonic.buffer.mem"]
mode = "run"
result = 42
hosted = true
*/
#include <memory>
#include <memory_resource>
namespace p = std::pmr;
int main() {
  alignas(16) unsigned char data[64];
  p::monotonic_buffer_resource m(data + 1, 63, p::null_memory_resource());
  void *x = m.allocate(23, 8);
  void *y = m.allocate(16, 16);
  return x == data + 8 && y == data + 32 ? 42 : 1;
}
