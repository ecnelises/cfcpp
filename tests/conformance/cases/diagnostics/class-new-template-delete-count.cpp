/* cf-test
purpose = "Require at least two parameters for operator delete templates."
clauses = ["basic.stc.dynamic.deallocation"]
mode = "diagnose"
code = "E.allocation.template"
*/
#include <new>
#include <cstdlib>
template <int N> void operator delete(void *); // cf-fail
