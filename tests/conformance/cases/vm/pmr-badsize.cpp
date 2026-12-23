/* cf-test
purpose = "Check the nonzero initial size for a monotonic resource."
clauses = ["mem.res.monotonic.buffer.ctor"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
*/
#include <memory>
#include <memory_resource>
namespace p = std::pmr;
int main() { p::monotonic_buffer_resource m(std::size_t(0)); } // cf-fail
