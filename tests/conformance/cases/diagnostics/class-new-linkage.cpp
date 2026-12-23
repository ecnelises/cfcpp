/* cf-test
purpose = "Reject conflicting linkage for an implicitly declared operator new."
clauses = ["dcl.link"]
mode = "diagnose"
code = "E.allocation.scope"
*/
#include <new>
#include <cstdlib>
extern "C" void *operator new(std::size_t); // cf-fail
