/* cf-test
purpose = "Prefer sized destroying delete over an unsized usual member."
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
  void operator delete(S *p, std::destroying_delete_t, std::size_t n) {
    if (n == sizeof(S))
      count = p->x;
    p->~S();
    ::operator delete(p);
  }
  void operator delete(void *p) {
    count = 1;
    ::operator delete(p);
  }
};
int main() {
  delete new S{42};
  return count;
}
