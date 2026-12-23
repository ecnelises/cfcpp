/* cf-test
purpose = "Reject internal linkage for a global allocation function."
clauses = ["basic.stc.dynamic.allocation"]
mode = "diagnose"
code = "E.allocation.scope"
*/
#include <new>
#include <cstdlib>
static void *operator new(std::size_t, int); // cf-fail
