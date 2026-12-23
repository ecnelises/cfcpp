/* cf-test
purpose = "Call static class allocation and deallocation without spelling static."
clauses = ["class.free","expr.new","expr.delete"]
mode = "run"
result = 42
hosted = true
*/
#include <new>
#include <cstdlib>
int count;
struct S {
  int i;
  void *operator new(std::size_t n) {
    ++count;
    return ::operator new(n);
  }
  void operator delete(void *p) noexcept {
    ++count;
    ::operator delete(p);
  }
};
int main() {
  S *p = new S{40};
  int k = p->i;
  delete p;
  return k + count;
}
