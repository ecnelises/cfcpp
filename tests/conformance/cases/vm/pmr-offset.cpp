/* cf-test
purpose = "Reject an aligned interior pointer on deallocation."
clauses = ["mem.res.private","mem.res.public"]
mode = "vm-ub"
code = "E.vm.ub.deallocation"
*/
#include <memory>
#include <memory_resource>
namespace p = std::pmr;
int main() {
  auto r = p::new_delete_resource();
  auto a = static_cast<unsigned char *>(r->allocate(12, 4));
  r->deallocate(a + 4, 12, 4); // cf-fail
}
