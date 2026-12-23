/* cf-test
purpose = "Recover the requested memory resource from a rebound allocator."
clauses = ["vector.bool"]
mode = "run"
result = 42
hosted = true
*/
#include <vector>
#include <type_traits>
#include <memory_resource>
int main() {
  std::pmr::monotonic_buffer_resource r;
  std::pmr::vector<bool> v(&r);
  v.resize(65, true);
  v[0] = false;
  return v.get_allocator().resource() == &r && !v.front() && v.back() ? 42 : 1;
}
