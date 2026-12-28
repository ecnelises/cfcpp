/* cf-test
purpose = "An implicit overriding destructor destroys the extra member before its shared-base array element."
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
    if (!n || trace != 8281)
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
struct Last : Item {
  int fields[3];
  struct Marker {
    ~Marker() { trace = trace * 10 + 8; }
  } marker;
};
int main() {
  auto p = new Last[2];
  delete[] p;
  return trace == 8281 && freed == 1 && !bad ? 42 : 1;
}
