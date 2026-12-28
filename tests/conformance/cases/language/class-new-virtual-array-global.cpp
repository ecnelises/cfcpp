/* cf-test
purpose = "Bypass class deallocation for a globally qualified array delete even when no virtual element was constructed."
clauses = ["expr.delete", "class.free", "class.dtor"]
hosted = true
mode = "run"
result = 42
*/
#include <new>
int destroyed, member;
struct Item {
  int x;
  virtual ~Item() { destroyed = destroyed * 10 + x; }
  static void operator delete[](void *p, decltype(sizeof(0))) {
    ++member;
    ::operator delete[](p);
  }
};
int main() {
  Item *p = ::new Item[0];
  ::delete[] p;
  if (destroyed || member)
    return 1;
  p = ::new Item[2];
  p[0].x = 2;
  p[1].x = 4;
  ::delete[] p;
  return member ? 2 : destroyed;
}
