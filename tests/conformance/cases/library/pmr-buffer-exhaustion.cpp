/* cf-test
purpose = "Deallocation does not replenish monotonic buffer space."
clauses = ["mem.res.monotonic.buffer","mem.res.monotonic.buffer.mem"]
mode = "run"
result = 42
hosted = true
*/
#include <memory>
#include <memory_resource>
namespace p = std::pmr;
int main() {
  alignas(16) unsigned char data[32];
  p::monotonic_buffer_resource m(data, 32, p::null_memory_resource());
  try {
    auto a = m.allocate(32);
    m.deallocate(a, 32);
    auto b = m.allocate(1, 1);
  } catch (const std::bad_alloc &) {
    return 42;
  }
  return 1;
}
