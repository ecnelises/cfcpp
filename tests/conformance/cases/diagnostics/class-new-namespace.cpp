/* cf-test
purpose = "Reject an allocation function in a named namespace."
clauses = ["basic.stc.dynamic.allocation"]
mode = "diagnose"
code = "E.allocation.scope"
*/
#include <new>
#include <cstdlib>
namespace N {
void *operator new(std::size_t, int); // cf-fail
}
