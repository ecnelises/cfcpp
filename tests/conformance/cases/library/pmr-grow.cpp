/* cf-test
purpose = "Request aligned chunks, release them, and restart allocation."
clauses = ["mem.res.monotonic.buffer","mem.res.monotonic.buffer.mem"]
mode = "run"
result = 42
hosted = true
*/
#include <memory>
#include <memory_resource>
namespace p = std::pmr;
int main() {
  p::monotonic_buffer_resource m(8);
  auto a = m.allocate(4);
  auto b = m.allocate(16, 64);
  auto c = m.allocate(1024, 128);
  m.release();
  auto d = m.allocate(32);
  return d && m.upstream_resource() == p::get_default_resource() ? 42 : 1;
}
