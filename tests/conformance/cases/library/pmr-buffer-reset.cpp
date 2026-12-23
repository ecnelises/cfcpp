/* cf-test
purpose = "Reset to the original external buffer after release."
clauses = ["mem.res.monotonic.buffer","mem.res.monotonic.buffer.mem"]
mode = "run"
result = 42
hosted = true
*/
#include <memory>
#include <memory_resource>
namespace p = std::pmr;
int main() {
  alignas(16) std::byte data[16];
  p::monotonic_buffer_resource m(data, 16, p::null_memory_resource());
  auto x = m.allocate(16);
  m.release();
  return m.allocate(16) == data ? 42 : 1;
}
