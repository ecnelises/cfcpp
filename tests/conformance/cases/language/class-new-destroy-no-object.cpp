/* cf-test
purpose = "Do not invoke destroying delete on an unconstructed object."
clauses = ["expr.new","except.ctor"]
mode = "run"
result = 42
hosted = true
*/
#include <new>
#include <cstdlib>
int count;
alignas(16) unsigned char storage[32];
struct S {
  S() { throw 42; }
  void *operator new(std::size_t) { return storage; }
  void operator delete(S *p, std::destroying_delete_t) {
    ++count;
    p->~S();
  }
};
int main() {
  try {
    new S;
  } catch (int x) {
    return count == 0 ? x : 1;
  }
  return 2;
}
