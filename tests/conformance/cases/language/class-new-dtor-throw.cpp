/* cf-test
purpose = "Release storage even when destruction throws."
clauses = ["expr.new","expr.delete","except.ctor"]
mode = "run"
result = 42
hosted = true
*/
#include <new>
#include <cstdlib>
int count;
struct X {
  ~X() noexcept(false) { throw 41; }
  void operator delete(void *p) {
    ++count;
    ::operator delete(p);
  }
};
int main() {
  try {
    delete new X;
  } catch (int v) {
    return v + count;
  }
  return 1;
}
