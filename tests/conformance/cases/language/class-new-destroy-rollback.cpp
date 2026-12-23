/* cf-test
purpose = "Choose non-destroying deallocation when no object was constructed."
clauses = ["class.free","expr.new","expr.delete"]
mode = "run"
result = 42
hosted = true
*/
#include <new>
#include <cstdlib>
int calls;
struct S {
  S() { throw 42; }
  void *operator new(std::size_t n) { return ::operator new(n); }
  void operator delete(S *p, std::destroying_delete_t) {
    ++calls;
    p->~S();
    ::operator delete(p);
  }
  void operator delete(void *p) {
    ++calls;
    ::operator delete(p);
  }
};
int main() {
  try {
    new S;
  } catch (int x) {
    return calls == 1 ? x : 1;
  }
  return 1;
}
