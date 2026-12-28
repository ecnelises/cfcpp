/* cf-test
purpose = "Delete through a virtual base and through the most derived class both invoke the complete destructor once."
clauses = ["class.dtor", "expr.delete", "class.virtual"]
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
struct Item : Lead, virtual Side {
  ~Item() override { trace_value = trace_value * 10 + 4; }
};
int main() {
  Side *s = new Item;
  delete s;
  if (trace_value != 42)
    return 1;
  trace_value = 0;
  Item *p = new Item;
  delete p;
  return trace_value;
}
