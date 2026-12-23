/* cf-test
purpose = "Pass the most derived size to inherited sized deallocation."
clauses = ["class.free","expr.new","expr.delete"]
mode = "run"
result = 42
hosted = true
*/
#include <new>
#include <cstdlib>
std::size_t bytes;
struct B {
  virtual ~B() {}
  void operator delete(void *p, std::size_t n) {
    bytes = n;
    ::operator delete(p);
  }
};
struct D : B {
  int a[5];
};
int main() {
  B *p = new D;
  delete p;
  return bytes == sizeof(D) ? 42 : 1;
}
