/* cf-test
purpose = "A copy of a polymorphic string selects the default resource."
clauses = ["string.cons","mem.poly.allocator.class"]
mode = "run"
result = 42
hosted = true
*/
#include <memory_resource>
#include <string>
int main() {
  std::pmr::monotonic_buffer_resource res;
  std::pmr::string s(90, 'x', &res);
  auto t = s;
  return s == t && s.get_allocator().resource() == &res &&
                 t.get_allocator().resource() ==
                     std::pmr::get_default_resource()
             ? 42
             : 1;
}
