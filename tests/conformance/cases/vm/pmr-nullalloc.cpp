/* cf-test
purpose = "Reject a null pointer passed to a polymorphic allocator."
clauses = ["mem.poly.allocator.ctor"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
*/
#include <memory>
#include <memory_resource>
namespace p = std::pmr;
int main() { p::polymorphic_allocator<int> a(nullptr); } // cf-fail
