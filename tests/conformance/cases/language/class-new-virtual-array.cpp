/* cf-test
purpose = "Use array deletion even with a virtual destructor."
clauses = ["class.free","expr.new","expr.delete"]
mode = "run"
result = 42
hosted = true
*/
#include <new>
#include <cstdlib>
int log;
struct S {
  int x;
  virtual ~S() { log = log * 10 + x; }
  void operator delete[](void *p) { ::operator delete[](p); }
};
int main() {
  S *p = new S[2];
  p[0].x = 2;
  p[1].x = 4;
  delete[] p;
  return log;
}
