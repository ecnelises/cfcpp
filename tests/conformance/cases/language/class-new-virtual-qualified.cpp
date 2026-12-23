/* cf-test
purpose = "Perform dynamic destruction and bypass class delete for a qualified delete."
clauses = ["class.free","expr.new","expr.delete"]
mode = "run"
result = 42
hosted = true
*/
#include <new>
#include <cstdlib>
int count;
struct B {
  virtual ~B() { ++count; }
};
struct D : B {
  ~D() { ++count; }
  int i = 0;
  void operator delete(void *p) {
    ++count;
    ::operator delete(p);
  }
};
int main() {
  B *p = new D;
  ::delete p;
  return count == 2 ? 42 : 1;
}
