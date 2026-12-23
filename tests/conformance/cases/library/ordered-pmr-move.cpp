/* cf-test
purpose = "Rebuild a set in another monotonic resource."
clauses = ["set.cons","mem.poly.allocator.class"]
mode = "run"
result = 42
hosted = true
*/
#include <set>
#include <utility>
#include <memory_resource>
int main() {
  std::pmr::monotonic_buffer_resource a, b;
  std::pmr::set<int> s({20, 22}, &a);
  std::pmr::set<int> t(std::move(s), &b);
  return t.get_allocator().resource() == &b ? *t.begin() + *t.rbegin() : 1;
}
