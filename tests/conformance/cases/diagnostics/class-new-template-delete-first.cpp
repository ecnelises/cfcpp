/* cf-test
purpose = "Require the first deallocation parameter to be independent."
clauses = ["basic.stc.dynamic.deallocation"]
mode = "diagnose"
code = "E.allocation.template"
*/
#include <new>
#include <cstdlib>
template <class T> void operator delete(T *, int); // cf-fail
