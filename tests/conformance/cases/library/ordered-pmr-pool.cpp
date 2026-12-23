/* cf-test
purpose = "Reinsert a modified element using a pool resource."
clauses = ["multiset.overview","mem.res.pool"]
mode = "run"
result = 42
hosted = true
*/
#include <set>
#include <utility>
#include <memory_resource>
int main() {
  std::pmr::unsynchronized_pool_resource r;
  std::pmr::multiset<int> s({20, 22, 20}, &r);
  auto i = s.extract(20);
  i.value() = 1;
  s.insert(std::move(i));
  s.erase(1);
  return *s.begin() + *s.rbegin();
}
