// The allocating unit explicitly selects global new[]. The only
// definition of the class deallocator is in the consuming unit.
#include <new>
using Size = decltype(sizeof(0));
struct Item {
  int id;
  Item();
  virtual ~Item();
  static void operator delete[](void *, Size);
};
extern "C" Item *create();
extern "C" int live();
#ifdef PROVIDER
static int count;
Item::Item() : id(++count) {}
Item::~Item() {
  if (count == id)
    --count;
  else
    count = -1;
}
extern "C" Item *create() { return ::new Item[3]; }
extern "C" int live() { return count; }
#else
static int called;
void Item::operator delete[](void *p, Size n) {
  called = live() == 0 && n == sizeof(Size) + 3 * sizeof(Item) ? 42 : 1;
  ::operator delete[](p);
}
int main() {
  auto p = create();
  if (live() != 3)
    return 99;
  delete[] p;
  return called;
}
#endif
