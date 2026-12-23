/* cf-test
purpose = "Reject a node owned by a different memory resource."
clauses = ["associative.reqmts"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
*/
#include <set>
#include <memory_resource>
#include <utility>
int main() {
  std::pmr::monotonic_buffer_resource a, b;
  std::pmr::set<int> s(&a), t(&b);
  s.insert(1);
  auto h = s.extract(1);
  t.insert(std::move(h)); // cf-fail
}
