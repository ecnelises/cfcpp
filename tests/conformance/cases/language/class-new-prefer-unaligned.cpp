/* cf-test
purpose = "Prefer ordinary unaligned operators for fundamental alignment."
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
  void *operator new(std::size_t n) {
    count = 1;
    return ::operator new(n);
  }
  void *operator new(std::size_t n, std::align_val_t a) {
    count = 3;
    return ::operator new(n, a);
  }
  void operator delete(void *p, std::align_val_t a) {
    count += 1;
    ::operator delete(p, a);
  }
  void operator delete(void *p) {
    count += 41;
    ::operator delete(p);
  }
};
int main() {
  delete new S;
  return count;
}
