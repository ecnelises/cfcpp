/* cf-test
purpose = "Require void pointer for ordinary deallocation."
clauses = ["basic.stc.dynamic.deallocation"]
mode = "diagnose"
code = "E.delete.signature"
*/
#include <new>
#include <cstdlib>
struct S {
  void operator delete(S *); // cf-fail
};
