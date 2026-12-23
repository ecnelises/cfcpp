/* cf-test
purpose = "Reject a dependent result of operator new."
clauses = ["basic.stc.dynamic.allocation"]
mode = "diagnose"
code = "E.allocation.template"
*/
#include <new>
#include <cstdlib>
template <class T> T *operator new(std::size_t, T); // cf-fail
