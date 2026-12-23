/* cf-test
purpose = "Reject a deallocation by an unequal resource."
clauses = ["mem.res.private","mem.res.eq"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
*/
#include <memory>
#include <memory_resource>
namespace p = std::pmr;
int main() {
  auto r = p::new_delete_resource();
  void *a = r->allocate(12, 4);
  p::null_memory_resource()->deallocate(a, 12, 4); // cf-fail
}
