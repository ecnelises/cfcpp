/* cf-test
purpose = "Reject merging sets with unequal allocators."
clauses = ["associative.reqmts"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
*/
#include <set>
#include <memory_resource>
int main() {
  std::pmr::monotonic_buffer_resource a, b;
  std::pmr::set<int> s(&a), t(&b);
  s.merge(t); // cf-fail
}
