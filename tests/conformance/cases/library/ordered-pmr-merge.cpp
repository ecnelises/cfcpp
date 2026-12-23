/* cf-test
purpose = "Merge equivalent entries allocated from one resource."
clauses = ["multimap.overview","associative.reqmts"]
mode = "run"
result = 42
hosted = true
*/
#include <map>
#include <memory_resource>
int main() {
  std::pmr::monotonic_buffer_resource r;
  std::pmr::multimap<int, int> m(&r), n(&r);
  m.emplace(1, 20);
  n.emplace(1, 22);
  m.merge(n);
  return n.empty() ? m.begin()->second + m.rbegin()->second : 1;
}
