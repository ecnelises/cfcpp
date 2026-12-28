/* cf-test
purpose = "Reject a deleted aligned array allocation overload even when the class also declares an unaligned allocation function."
clauses = ["expr.new", "class.free", "dcl.fct.def.delete"]
mode = "diagnose"
code = "E.overload.deleted"
*/
#include <new>
struct alignas(64) Cell {
  static void *operator new[](decltype(sizeof(0)));
  static void *operator new[](decltype(sizeof(0)), std::align_val_t) = delete;
  ~Cell() {}
};
auto make() { return new Cell[3]; } // cf-fail
