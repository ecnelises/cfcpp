/* cf-test
purpose = "Reverse array destruction and pass back all allocation overhead."
clauses = ["class.free","expr.new","expr.delete"]
mode = "run"
result = 42
hosted = true
*/
#include <new>
#include <cstdlib>
int log;
std::size_t bytes;
struct S {
  int v;
  ~S() { log = 10 * log + v; }
  void *operator new[](std::size_t n) {
    bytes = n;
    return std::malloc(n);
  }
  void operator delete[](void *p, std::size_t n) {
    if (bytes != n)
      log = 0;
    std::free(p);
  }
};
int main() {
  auto p = new S[2]{{2}, {4}};
  delete[] p;
  return log;
}
