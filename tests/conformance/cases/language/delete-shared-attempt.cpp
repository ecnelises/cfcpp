/* cf-test
purpose = "Construction failure destroys only the completed prefix before calling the inherited array deallocator."
clauses = ["expr.delete", "class.mi", "except.ctor"]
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
struct Item : Left, Right, Storage {
  int v = ++next;
  Item() {
    if (v == 3)
      throw 19;
  }
  int id() const override { return v; }
  ~Item() override { trace = trace * 10 + v; }
};
int main() {
  try {
    auto p = new Item[5];
    delete[] p;
  } catch (int n) {
    return n == 19 && trace == 21 && !bad && freed == 1 ? 42 : 1;
  }
  return 2;
}
