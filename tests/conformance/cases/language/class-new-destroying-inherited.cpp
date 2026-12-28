/* cf-test
purpose = "An inherited destroying delete receives the secondary class pointer and may invoke its virtual destructor."
clauses = ["expr.delete", "class.free", "class.access.base"]
hosted = true
mode = "run"
result = 42
*/
#include <new>
int value;
struct Lead { virtual int first() { return 12; } };
struct Side;
void *expected;
Side *part;
struct Side {
  virtual ~Side() { value += 2; }
  static void operator delete(Side *p, std::destroying_delete_t) noexcept {
    if (p == part) {
      value = 40;
      p->~Side();
    }
    ::operator delete(expected);
  }
};
struct Item : Lead, Side {};
int main() {
  Item *p = new Item;
  expected = p;
  part = p;
  delete p;
  return value;
}
