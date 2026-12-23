/* cf-test
purpose = "Propagate a constructor exception after a nothrow allocation."
clauses = ["expr.new","expr.delete","except.ctor"]
mode = "run"
result = 42
hosted = true
*/
#include <new>
#include <cstdlib>
int calls;
struct X {
  X() { throw 42; }
  void *operator new(std::size_t n, const std::nothrow_t &) noexcept {
    return std::malloc(n);
  }
  void operator delete(void *p, const std::nothrow_t &) noexcept {
    ++calls;
    std::free(p);
  }
};
int main() {
  try {
    new (std::nothrow) X;
  } catch (int i) {
    return calls == 1 ? i : 1;
  }
  return 2;
}
