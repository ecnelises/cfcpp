/* cf-test
purpose = "A unique static deallocation function can still require an ambiguous conversion to a repeated base."
clauses = ["expr.delete", "class.free", "class.access.base"]
mode = "diagnose"
code = "E.delete.destroying"
*/
#include <new>
struct Base {
  static void operator delete(Base *, std::destroying_delete_t) noexcept;
};
struct Left : Base {};
struct Right : Base {};
struct Item : Left, Right {};
void remove(Item *p) {
  delete p; // cf-fail
}
