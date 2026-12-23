/* cf-test
purpose = "Destroy the completed prefix before sized array rollback."
clauses = ["expr.new","expr.delete","except.ctor"]
mode = "run"
result = 42
hosted = true
*/
#include <new>
#include <cstdlib>
int count, log;
std::size_t bytes;
struct S {
  int id;
  S() : id(++count) {
    if (count == 3)
      throw 40;
  }
  ~S() { log = log * 10 + id; }
  void *operator new[](std::size_t n) {
    bytes = n;
    return ::operator new[](n);
  }
  void operator delete[](void *p, std::size_t n) noexcept {
    if (n == bytes)
      log *= 2;
    ::operator delete[](p);
  }
};
int main() {
  try {
    new S[5];
  } catch (int) {
    return log;
  }
  return 1;
}
