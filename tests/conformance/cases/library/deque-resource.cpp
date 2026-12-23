/* cf-test
purpose = "Use the selected polymorphic memory resource for both ends."
clauses = ["deque.syn","mem.poly.allocator.class"]
mode = "run"
result = 42
hosted = true
*/
#include <deque>
#include <memory_resource>
int main() {
  alignas(16) unsigned char buffer[4096];
  std::pmr::monotonic_buffer_resource pool(buffer, sizeof(buffer));
  std::pmr::deque<int> d(&pool);
  d.push_back(20);
  d.push_front(22);
  return d.get_allocator().resource() == &pool ? d[0] + d[1] : 1;
}
