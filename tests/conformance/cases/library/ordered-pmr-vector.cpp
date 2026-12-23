/* cf-test
purpose = "Propagate the map allocator to a default-initialized vector."
clauses = ["map.access","mem.poly.allocator.class"]
mode = "run"
result = 42
hosted = true
*/
#include <map>
#include <memory_resource>
#include <vector>
int main() {
  std::pmr::monotonic_buffer_resource r;
  std::pmr::map<int, std::pmr::vector<int>> m(&r);
  m[1].push_back(42);
  return m.at(1).get_allocator().resource() == &r ? m.at(1).back() : 1;
}
