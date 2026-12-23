/* cf-test
purpose = "Require the enclosing class pointer for destroying delete."
clauses = ["basic.stc.dynamic.deallocation"]
mode = "diagnose"
code = "E.delete.signature"
*/
#include <new>
#include <cstdlib>
struct S {
  void operator delete(void *, std::destroying_delete_t); // cf-fail
};
