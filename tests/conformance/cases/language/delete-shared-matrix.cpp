/* cf-test
purpose = "Count every leaf exactly once when the destructor of a row element uses a shared base."
clauses = ["expr.delete", "class.mi", "class.dtor", "expr.new"]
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
    if (!n || trace != 654321)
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
using Row = Item[2];
int main() {
  auto p = new Row[3];
  if (p[1][1].id() != 4)
    return 1;
  delete[] p;
  return trace == 654321 && freed == 1 && !bad ? 42 : 2;
}
