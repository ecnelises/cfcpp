/* cf-test
purpose = "Choose destroying delete through a virtual base destructor."
clauses = ["class.free","expr.new","expr.delete"]
mode = "run"
result = 42
hosted = true
*/
#include <new>
#include <cstdlib>
int log;
struct B {
  virtual ~B() { log += 2; }
};
struct D : B {
  int x = 40;
  void operator delete(D *p, std::destroying_delete_t) {
    log = p->x;
    p->~D();
    ::operator delete(p);
  }
};
int main() {
  B *p = new D;
  delete p;
  return log;
}
