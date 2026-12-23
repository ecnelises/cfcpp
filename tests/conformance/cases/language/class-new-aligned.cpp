/* cf-test
purpose = "Retry allocation overload resolution with an alignment argument."
clauses = ["class.free","expr.new","expr.delete"]
mode = "run"
result = 42
hosted = true
*/
#include <new>
#include <cstdlib>
int count;
struct S {
  int x;
  void *operator new(std::size_t n, std::align_val_t a) {
    count = int(a);
    return ::operator new(n, a);
  }
  void operator delete(void *p, std::align_val_t a) {
    count += int(a);
    ::operator delete(p, a);
  }
};
int main() {
  auto p = new S;
  delete p;
  return count == 2 * alignof(S) ? 42 : 1;
}
