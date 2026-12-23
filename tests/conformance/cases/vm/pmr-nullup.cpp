/* cf-test
purpose = "Require a valid upstream resource."
clauses = ["mem.res.monotonic.buffer.ctor"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
*/
#include <memory>
#include <memory_resource>
namespace p = std::pmr;
int main() { p::monotonic_buffer_resource m(nullptr); } // cf-fail
