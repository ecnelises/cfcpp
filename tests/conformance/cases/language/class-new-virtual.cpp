/* cf-test
purpose = "Use the derived deallocation function for a virtual destructor."
clauses = ["class.free","expr.new","expr.delete"]
mode = "run"
result = 42
hosted = true
*/
#include <new>
#include <cstdlib>
int log;
struct B {
  virtual ~B() { log = log * 10 + 2; }
  void operator delete(void *p, std::size_t n) {
    log = 1;
    ::operator delete(p);
  }
};
struct D : B {
  ~D() { log = 4; }
  void operator delete(void *p) { ::operator delete(p); }
};
int main() {
  B *p = new D;
  delete p;
  return log;
}
