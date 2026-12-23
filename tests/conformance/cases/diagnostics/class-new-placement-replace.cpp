/* cf-test
purpose = "Disallow replacement of nonallocating placement new."
clauses = ["new.delete.placement"]
mode = "diagnose"
code = "E.sema"
*/
#include <new>
#include <cstdlib>
void *operator new(std::size_t, void *p) noexcept { return p; } // cf-fail
