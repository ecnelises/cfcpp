/* cf-test
purpose = "A destroying delete selected through a secondary base owns destruction except on a globally qualified delete."
clauses = ["class.free", "expr.delete", "class.dtor"]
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
  int value = 3;
  ~Item() override { trace_value = trace_value * 10 + 4; }
  static void operator delete(Item *p, std::destroying_delete_t) noexcept {
    trace_value = p->value;
    p->~Item();
    ::operator delete(p);
  }
};
int main() {
  Side *p = new Item;
  delete p;
  if (trace_value != 342)
    return 1;
  trace_value = 0;
  p = new Item;
  ::delete p;
  return trace_value;
}
