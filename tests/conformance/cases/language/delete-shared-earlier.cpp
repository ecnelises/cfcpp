/* cf-test
purpose = "A virtual base before its enclosing arm still leads to the complete array element for destruction."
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
    if (!n || trace != 21)
      bad = 1;
    ++freed;
    ::operator delete[](p);
  }
};
struct Item : virtual Right, Storage {
  int v = ++next;
  int id() const override { return v; }
  ~Item() override { trace = trace * 10 + v; }
};
int main() {
  Item *p = new Item[2];
  if (static_cast<Pair *>(p + 1)->id() != 2)
    return 1;
  delete[] p;
  return !bad && trace == 21 && freed == 1 ? 42 : 2;
}
