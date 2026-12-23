/* cf-test
purpose = "Require at least two parameters for operator new templates."
clauses = ["basic.stc.dynamic.allocation"]
mode = "diagnose"
code = "E.allocation.template"
*/
#include <new>
#include <cstdlib>
template <int N> void *operator new(std::size_t); // cf-fail
