/* cf-test
purpose = "Use a monotonic resource for set node storage."
clauses = ["set.overview","mem.poly.allocator.class"]
mode = "run"
result = 42
hosted = true
*/
#include <set>
#include <memory_resource>
int main() {
  std::pmr::monotonic_buffer_resource r;
  std::pmr::set<int> s(&r);
  s.insert({20, 22});
  return s.get_allocator().resource() == &r ? *s.begin() + *s.rbegin() : 1;
}
