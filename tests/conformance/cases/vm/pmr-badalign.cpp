/* cf-test
purpose = "Reject a non-power-of-two resource alignment."
clauses = ["mem.res.private","mem.res.public"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
*/
#include <memory>
#include <memory_resource>
namespace p = std::pmr;
int main() {
  auto r = p::new_delete_resource();
  auto a = r->allocate(12, 3); // cf-fail
}
