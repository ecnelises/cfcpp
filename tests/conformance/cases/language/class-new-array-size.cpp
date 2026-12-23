/* cf-test
purpose = "Provide the original size for an array of trivial elements."
clauses = ["class.free","expr.new","expr.delete"]
mode = "run"
result = 42
hosted = true
*/
#include <new>
#include <cstdlib>
int count;
std::size_t bytes;
struct S {
  int v;
  void *operator new[](std::size_t n) {
    bytes = n;
    return ::operator new[](n);
  }
  void operator delete[](void *p, std::size_t n) {
    if (n == bytes && n >= 3 * sizeof(S))
      count = 42;
    ::operator delete[](p);
  }
};
int main() {
  auto p = new S[3];
  delete[] p;
  return count;
}
