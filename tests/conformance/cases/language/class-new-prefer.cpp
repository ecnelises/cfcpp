/* cf-test
purpose = "Prefer unsized class delete when both forms are available."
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
  void operator delete(void *p, std::size_t) {
    count = 1;
    ::operator delete(p);
  }
  void operator delete(void *p) {
    count = 42;
    ::operator delete(p);
  }
};
int main() {
  delete new S;
  return count;
}
