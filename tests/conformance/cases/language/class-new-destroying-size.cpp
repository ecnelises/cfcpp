/* cf-test
purpose = "Adjust the first parameter of a nonvirtual destroying delete without changing the size of the deleted object."
clauses = ["expr.delete", "class.free", "class.access.base"]
hosted = true
mode = "run"
result = 42
*/
#include <new>
#include <cstddef>
void *original;
int value;
struct Side;
Side *subobject;
struct Lead { int n = 7; };
struct Side {
  int k = 2;
  ~Side() { ++value; }
  static void operator delete(Side *, std::destroying_delete_t, std::size_t) noexcept;
};
struct Item : Lead, Side {
  int data[4];
  ~Item() { ++value; }
};
void Side::operator delete(Side *p, std::destroying_delete_t, std::size_t bytes) noexcept {
  if (p == subobject && bytes == sizeof(Item)) {
    value = p->k * 20;
    static_cast<Item *>(p)->~Item();
  }
  ::operator delete(original);
}
int main() {
  Item *p = new Item;
  original = p;
  subobject = p;
  delete p;
  return value;
}
