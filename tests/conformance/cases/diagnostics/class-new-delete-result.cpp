/* cf-test
purpose = "Require void return for all deallocation functions."
clauses = ["basic.stc.dynamic.deallocation"]
mode = "diagnose"
code = "E.delete.signature"
*/
#include <new>
#include <cstdlib>
struct S {
  int operator delete(void *); // cf-fail
};
