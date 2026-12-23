/* cf-test
purpose = "Reject swapping unequal nonpropagating allocators."
clauses = ["container.requirements.general"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
*/
#include <set>
#include <memory_resource>
int main() {
  std::pmr::monotonic_buffer_resource a, b;
  std::pmr::set<int> s(&a), t(&b);
  s.swap(t); // cf-fail
}
