/* cf-test
purpose = "Invoke the usual deallocation function on construction failure."
clauses = ["class.free","expr.new","expr.delete"]
mode = "run"
result = 42
hosted = true
*/
#include <new>
#include <cstdlib>
int count;
struct S {
  S() { throw 42; }
  void *operator new(std::size_t n) {
    ++count;
    return ::operator new(n);
  }
  void operator delete(void *p) {
    ++count;
    ::operator delete(p);
  }
};
int main() {
  try {
    new S;
  } catch (int i) {
    return count == 2 ? i : 1;
  }
  return 2;
}
