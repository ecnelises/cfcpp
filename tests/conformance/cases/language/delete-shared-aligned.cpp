/* cf-test
purpose = "An over-aligned virtual array passes the allocation size and alignment to the class deallocator."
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
  static void operator delete[](void *p, Size n, std::align_val_t a) noexcept {
    if (!n || trace != 321 || Size(a) != 64)
      bad = 1;
    ++freed;
    ::operator delete[](p, a);
  }
};
struct alignas(64) Item : Left, Right, Storage {
  int v = ++next;
  int id() const override { return v; }
  ~Item() override { trace = trace * 10 + v; }
};
int main() {
  auto p = new Item[3];
  if (reinterpret_cast<Size>(p) % 64)
    return 1;
  delete[] p;
  return trace == 321 && freed == 1 && !bad ? 42 : 2;
}
