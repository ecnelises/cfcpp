/* cf-test
purpose = "Preserve the array prefix for placement allocation and ordinary sized class delete."
clauses = ["expr.new","expr.delete"]
mode = "run"
result = 42
hosted = true
*/
#include <new>
#include <cstdlib>
int n;
struct S {
  int x;
  void *operator new[](std::size_t b, int i) {
    n = i;
    return ::operator new[](b);
  }
  void operator delete[](void *p, std::size_t bytes) {
    if (bytes >= 3 * sizeof(S))
      ++n;
    ::operator delete[](p);
  }
};
int main() {
  auto p = new (41) S[3];
  delete[] p;
  return n;
}
