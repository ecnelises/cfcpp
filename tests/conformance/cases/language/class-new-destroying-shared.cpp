/* cf-test
purpose = "A shared virtual base receives one destroying delete with the dynamic size from either static pointer type."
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
struct Lead { virtual int first() { return 12; } };
struct Side {
  int k = 2;
  virtual ~Side() { ++value; }
  static void operator delete(Side *, std::destroying_delete_t, std::size_t) noexcept;
};
struct Left : virtual Side {};
struct Right : virtual Side {};
struct Item : Lead, Left, Right {
  int data[4];
  ~Item() { ++value; }
};
void Side::operator delete(Side *p, std::destroying_delete_t, std::size_t bytes) noexcept {
  if (p == subobject && bytes == sizeof(Item)) {
    value = p->k * 20;
    p->~Side();
  }
  ::operator delete(original);
}
int main() {
  Item *p = new Item;
  original = p;
  subobject = p;
  Side *s = p;
  delete s;
  if (value != 42)
    return 1;
  value = 0;
  p = new Item;
  original = p;
  subobject = p;
  delete p;
  return value;
}
