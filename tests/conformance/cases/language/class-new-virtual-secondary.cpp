/* cf-test
purpose = "Virtual deletion adjusts secondary receivers, preserves adjacent slots and passes the dynamic size to inherited sized delete."
clauses = ["class.free", "expr.delete", "class.virtual"]
hosted = true
mode = "run"
result = 42
*/
#include <new>
#include <cstddef>
int trace_value;
struct Lead { virtual int a() const { return 10; } };
struct Side {
  virtual int b() const { return 12; }
  virtual ~Side() { trace_value = trace_value * 10 + 2; }
  virtual int c() const { return 13; }
};
void *address;
bool released;
std::size_t expected;
struct Item : Lead, Side {
  ~Item() override { trace_value = trace_value * 10 + 4; }
  virtual int tail() const { return 7; }
  static void operator delete(void *p, std::size_t bytes) noexcept {
    released = p == address && bytes == expected;
    ::operator delete(p);
  }
};
struct Member {
  ~Member() { trace_value = trace_value * 10 + 3; }
};
struct Large : Item {
  int data[5];
  Member m;
};
int main() {
  Item *p = new Large;
  address = p;
  expected = sizeof(Large);
  int n = p->a() + p->b() + p->c() + p->tail();
  delete p;
  if (!released || trace_value != 342)
    return 1;
  released = false;
  trace_value = 0;
  Item *q = new Item;
  address = q;
  expected = sizeof(Item);
  Side *s = q;
  delete s;
  return released && trace_value == 42 ? n : 2;
}
