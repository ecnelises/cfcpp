/* cf-test
purpose = "Reject the dependent result type of operator delete."
clauses = ["basic.stc.dynamic.deallocation"]
mode = "diagnose"
code = "E.allocation.template"
*/
#include <new>
#include <cstdlib>
template <class T> T operator delete(void *, T); // cf-fail
