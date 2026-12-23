/* cf-test
purpose = "Restrict destroying delete to single objects."
clauses = ["basic.stc.dynamic.deallocation"]
mode = "diagnose"
code = "E.delete.destroying"
*/
#include <new>
#include <cstdlib>
struct S {
  void operator delete[](S *, std::destroying_delete_t); // cf-fail
};
