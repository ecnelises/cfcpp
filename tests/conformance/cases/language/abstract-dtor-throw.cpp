/* cf-test
purpose = "Run array cleanup and deallocation before propagating a destructor exception through two abstract arms."
clauses = ["except.spec", "class.dtor", "class.mi", "except.ctor", "expr.delete"]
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
  virtual ~Side() noexcept(false) {}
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
  ~Item() noexcept(false) override {
    trace = trace * 10 + v;
    if (v == 2)
      throw 15;
  }
};
int main() {
  auto p = new Item[3];
  try {
    delete[] p;
  } catch (int n) {
    return n == 15 && trace == 321 && freed == 1 && !bad ? 42 : 2;
  }
  return 1;
}
