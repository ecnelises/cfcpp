/* cf-test
purpose = "Evaluate placement arguments once and reuse them on initialization failure."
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
  void *operator new(std::size_t n, int v, int &ref) {
    count = v;
    return ::operator new(n);
  }
  void operator delete(void *p, int v, int &ref) {
    if (count == v)
      ref += v;
    ::operator delete(p);
  }
};
int main() {
  int i = 19;
  try {
    new (++i, i) S;
  } catch (int e) {
    return i + e;
  }
  return 1;
}
