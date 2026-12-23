/* cf-test
purpose = "Allow class-specific placement into caller storage."
clauses = ["class.free","expr.new","expr.delete"]
mode = "run"
result = 42
hosted = true
*/
#include <new>
#include <cstdlib>
int calls;
struct X {
  int n;
  void *operator new(std::size_t n, void *storage) {
    calls++;
    return storage;
  }
  void operator delete(void *, void *) noexcept { calls++; }
};
int main() {
  alignas(X) unsigned char storage[sizeof(X)];
  X *p = new (storage) X{41};
  int v = p->n;
  p->~X();
  return v + calls;
}
