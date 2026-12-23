/* cf-test
purpose = "Use the PMR alias with a monotonic buffer resource."
clauses = ["list.syn"]
mode = "run"
result = 42
hosted = true
*/
#include <list>
#include <iterator>
#include <type_traits>
#include <utility>
#include <memory_resource>
int main() {
  std::pmr::monotonic_buffer_resource pool;
  std::pmr::list<int> l(&pool);
  l.push_front(20);
  l.emplace_front(22);
  return l.get_allocator().resource() == &pool
             ? l.front() + *std::next(l.begin())
             : 1;
}
