/* cf-test
purpose = "Preserve the common memory resource when assigning detached nodes."
clauses = ["container.node.cons"]
mode = "run"
result = 42
hosted = true
*/
#include <map>
#include <utility>
#include <memory_resource>
int main() {
  std::pmr::monotonic_buffer_resource r;
  std::pmr::map<int, int> m(&r), n(&r);
  m[1] = 20;
  m[2] = 22;
  auto i = m.extract(1);
  auto j = m.extract(2);
  i = std::move(j);
  n.insert(std::move(i));
  return n.at(2) + 20;
}
