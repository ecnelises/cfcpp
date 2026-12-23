/* cf-test
purpose = "Keep a growing vector inside a monotonic resource."
clauses = ["mem.res.monotonic.buffer","mem.res.monotonic.buffer.mem"]
mode = "run"
result = 42
hosted = true
*/
#include <memory>
#include <memory_resource>
namespace p = std::pmr;
#include <vector>
int main() {
  p::monotonic_buffer_resource m;
  p::vector<int> v(&m);
  for (int i = 0; i < 48; ++i)
    v.push_back(i);
  return v[42];
}
