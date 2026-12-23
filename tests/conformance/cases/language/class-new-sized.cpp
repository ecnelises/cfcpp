/* cf-test
purpose = "Pass the complete class size to sized delete."
clauses = ["class.free","expr.new","expr.delete"]
mode = "run"
result = 42
hosted = true
*/
#include <new>
#include <cstdlib>
std::size_t size;
struct S {
  int x;
  void operator delete(void *p, std::size_t n) {
    size = n;
    ::operator delete(p);
  }
};
int main() {
  auto p = new S{42};
  delete p;
  return size == sizeof(S) ? 42 : 1;
}
