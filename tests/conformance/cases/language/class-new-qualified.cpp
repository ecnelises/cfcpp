/* cf-test
purpose = "Bypass class operators with explicit global qualification."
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
  void *operator new(std::size_t n) {
    ++log;
    return ::operator new(n);
  }
  void operator delete(void *p) {
    ++log;
    ::operator delete(p);
  }
};
int main() {
  auto p = ::new S{42};
  auto v = p->x;
  ::delete p;
  return v + log;
}
