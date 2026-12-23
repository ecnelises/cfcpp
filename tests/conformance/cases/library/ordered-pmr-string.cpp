/* cf-test
purpose = "Propagate the map allocator to an emplaced polymorphic string."
clauses = ["map.modifiers","mem.poly.allocator.class"]
mode = "run"
result = 42
hosted = true
*/
#include <map>
#include <memory_resource>
#include <string>
int main() {
  std::pmr::monotonic_buffer_resource r;
  std::pmr::map<int, std::pmr::string> m(&r);
  m.try_emplace(1, 42, 'x');
  return m.at(1).get_allocator().resource() == &r ? m.at(1).size() : 1;
}
