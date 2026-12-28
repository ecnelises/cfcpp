/* cf-test
purpose = "An empty array has no virtual element to dispatch through and global deletion bypasses the member deallocator."
clauses = ["expr.delete", "class.mi", "class.free"]
hosted = true
mode = "run"
result = 42
*/
#include <new>
using Size = decltype(sizeof(0));
int next, trace, freed, bad;
struct First {
  virtual int id() const = 0;
};
struct Side {
  virtual ~Side() {}
};
struct Pair : First, Side {};
struct Left : virtual Pair {};
struct Right : virtual Pair {};
struct Storage {
  static void operator delete[](void *p, Size n) noexcept {
    if (trace != 0)
      bad = 1;
    ++freed;
    ::operator delete[](p);
  }
};
struct Item : Left, Right, Storage {
  int v = ++next;
  int id() const override { return v; }
  ~Item() override { trace = trace * 10 + v; }
};
int main() {
  Item *x = new Item[0];
  delete[] x;
  if (trace || next || bad || freed != 1)
    return 1;
  Item *y = ::new Item[0];
  ::delete[] y;
  if (trace || next || bad || freed != 1)
    return 2;
  Item *z = ::new Item[2];
  ::delete[] z;
  return !bad && trace == 21 && freed == 1 ? 42 : 3;
}
