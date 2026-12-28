/* cf-test
purpose = "An explicit virtual destructor call leaves storage intact and globally qualified delete bypasses the class deallocation function."
clauses = ["class.dtor", "expr.delete"]
hosted = true
mode = "run"
result = 42
*/
#include <new>
int trace_value;
struct Lead { virtual int a() const { return 10; } };
struct Side {
  virtual int b() const { return 12; }
  virtual ~Side() { trace_value = trace_value * 10 + 2; }
  virtual int c() const { return 13; }
};
struct Item : Lead, Side {
  ~Item() override { trace_value = trace_value * 10 + 4; }
  static void operator delete(void *p) noexcept {
    trace_value = -1;
    ::operator delete(p);
  }
};
int main() {
  Item *p = new Item;
  Side *s = p;
  s->~Side();
  ::operator delete(p);
  if (trace_value != 42)
    return 1;
  trace_value = 0;
  Side *q = new Item;
  ::delete q;
  return trace_value;
}
