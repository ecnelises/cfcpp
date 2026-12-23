/* cf-test
purpose = "Carry the original resource into an extracted map node."
clauses = ["map.overview","container.node.observers"]
mode = "run"
result = 42
hosted = true
*/
#include <map>
#include <memory_resource>
int main() {
  std::pmr::monotonic_buffer_resource r;
  std::pmr::map<int, int> m(&r);
  m[1] = 42;
  auto h = m.extract(1);
  return h.get_allocator().resource() == &r ? h.mapped() : 1;
}
