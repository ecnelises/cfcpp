/* cf-test
purpose = "When a secondary virtual destructor throws, clean up the base and invoke the selected delete before entering the handler."
clauses = ["expr.delete", "except.ctor", "class.dtor"]
hosted = true
mode = "run"
result = 42
*/
#include <new>
int trace_value;
struct Lead { virtual int a() const { return 10; } };
struct Side {
  virtual int b() const { return 12; }
  virtual ~Side() noexcept(false) { trace_value = trace_value * 10 + 2; }
  virtual int c() const { return 13; }
};
struct Item : Lead, Side {
  ~Item() noexcept(false) override { throw 40; }
  static void operator delete(void *p) noexcept {
    trace_value += 1;
    ::operator delete(p);
  }
};
int main() {
  Side *p = new Item;
  try {
    delete p;
  } catch (int n) {
    return trace_value == 3 ? n + 2 : 1;
  }
  return 2;
}
