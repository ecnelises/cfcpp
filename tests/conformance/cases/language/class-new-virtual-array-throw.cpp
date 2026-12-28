/* cf-test
purpose = "Finish reverse array destruction and invoke sized class deallocation before propagating a virtual destructor exception."
clauses = ["expr.delete", "except.ctor", "class.dtor", "class.free"]
hosted = true
mode = "run"
result = 42
*/
#include <new>
int steps, released, dead;
struct Item {
  int n = ++steps;
  virtual ~Item() noexcept(false) {
    dead = dead * 10 + n;
    if (n == 2)
      throw 17;
  }
  static void operator delete[](void *p, decltype(sizeof(0)) n) {
    if (dead == 321 && n >= 3 * sizeof(Item))
      ++released;
    ::operator delete[](p);
  }
};
int main() {
  auto *p = new Item[3];
  try {
    delete[] p;
  } catch (int e) {
    return e == 17 && dead == 321 && released == 1 ? 42 : 2;
  }
  return 1;
}
