/* cf-test
purpose = "Use the same default placement value if a constructor throws."
clauses = ["class.free","expr.new","expr.delete"]
mode = "run"
result = 42
hosted = true
*/
#include <new>
#include <cstdlib>
int count;
struct S {
  S() { throw 2; }
  void *operator new(std::size_t n, int a = 40) { return ::operator new(n); }
  void operator delete(void *p, int x) {
    count = x;
    ::operator delete(p);
  }
};
int main() {
  try {
    new S;
  } catch (int i) {
    return count + i;
  }
  return 1;
}
