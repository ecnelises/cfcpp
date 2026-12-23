/* cf-test
purpose = "Reject a second deallocation with identical arguments."
clauses = ["mem.res.private","mem.res.public"]
mode = "vm-ub"
code = "E.vm.ub.deallocation"
*/
#include <memory>
#include <memory_resource>
namespace p = std::pmr;
int main() {
  auto r = p::new_delete_resource();
  void *a = r->allocate(12, 4);
  r->deallocate(a, 12, 4);
  r->deallocate(a, 12, 4); // cf-fail
}
