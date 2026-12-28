/* cf-test
purpose = "Publicly reintroducing a destroying delete does not grant access to the private base conversion."
clauses = ["expr.delete", "class.free", "class.access.base"]
mode = "diagnose"
code = "E.delete.destroying"
*/
#include <new>
struct Base {
  static void operator delete(Base *, std::destroying_delete_t) noexcept;
};
struct Item : private Base {
public:
  using Base::operator delete;
};
void remove(Item *p) {
  delete p; // cf-fail
}
