/* cf-test
purpose = "Rebuild an equivalent group in a different polymorphic memory resource."
clauses = ["unord.multimap.cnstr","mem.poly.allocator.class"]
mode = "run"
result = 42
hosted = true
*/
#include <unordered_map>
#include <utility>
#include <memory_resource>
int main() {
  std::pmr::monotonic_buffer_resource a, b;
  std::pmr::unordered_multimap<int, int> s(&a);
  s.emplace(1, 20);
  s.emplace(1, 22);
  std::pmr::unordered_multimap<int, int> t(std::move(s), &b);
  int total = 0;
  for (auto &p : t)
    total += p.second;
  return t.get_allocator().resource() == &b ? total : 0;
}
