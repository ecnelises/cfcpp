/* cf-test
purpose = "A virtual array with a secondary destructor in a diamond destroys each complete element and releases storage once."
clauses = ["expr.delete", "class.mi", "class.dtor"]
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
    if (!n || trace != 321)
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
  auto p = new Item[3];
  Side *s = static_cast<Left *>(p + 1);
  if (dynamic_cast<Item *>(s) != p + 1 || p[2].id() != 3)
    return 1;
  delete[] p;
  return trace == 321 && !bad && freed == 1 ? 42 : 2;
}
