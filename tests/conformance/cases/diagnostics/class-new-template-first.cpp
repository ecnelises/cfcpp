/* cf-test
purpose = "Prevent dependence of the allocation size on a template parameter."
clauses = ["basic.stc.dynamic.allocation"]
mode = "diagnose"
code = "E.allocation.template"
*/
#include <new>
#include <cstdlib>
template <class T> void *operator new(T, int); // cf-fail
