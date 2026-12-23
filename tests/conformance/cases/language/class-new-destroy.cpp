/* cf-test
purpose = "Give destroying delete sole responsibility for calling the destructor."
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
  ~S() { ++count; }
  void operator delete(S *p, std::destroying_delete_t) {
    count += p->x;
    p->~S();
    ::operator delete(p);
  }
};
int main() {
  auto p = new S{41};
  delete p;
  return count;
}
