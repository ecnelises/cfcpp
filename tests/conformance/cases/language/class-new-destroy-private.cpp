/* cf-test
purpose = "Let destroying delete access a private destructor."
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
  void operator delete(S *p, std::destroying_delete_t) {
    count = p->x;
    p->~S();
    ::operator delete(p);
  }

private:
  ~S() {}
};
int main() {
  delete new S{42};
  return count;
}
