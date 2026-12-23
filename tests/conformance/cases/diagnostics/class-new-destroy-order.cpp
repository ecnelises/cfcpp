/* cf-test
purpose = "Require size before the alignment for destroying delete."
clauses = ["basic.stc.dynamic.deallocation"]
mode = "diagnose"
code = "E.delete.destroying"
*/
#include <new>
#include <cstdlib>
struct S {
  void operator delete(S *, std::destroying_delete_t, std::align_val_t, // cf-fail
                       std::size_t);
};
