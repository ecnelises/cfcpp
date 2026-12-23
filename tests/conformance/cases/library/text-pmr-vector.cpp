/* cf-test
purpose = "Propagate the vector resource to each nested string during construction and relocation."
clauses = ["string.cons","vector.cons","mem.poly.allocator.class"]
mode = "run"
result = 42
hosted = true
*/
#include <memory_resource>
#include <string>
#include <vector>
int main() {
  std::pmr::monotonic_buffer_resource r;
  std::pmr::vector<std::pmr::string> v(&r);
  v.emplace_back(80, 'a');
  v.emplace_back("hello");
  return v.front().size() == 80 && v.back() == "hello" &&
                 v[0].get_allocator().resource() == &r &&
                 v[1].get_allocator().resource() == &r
             ? 42
             : 0;
}
