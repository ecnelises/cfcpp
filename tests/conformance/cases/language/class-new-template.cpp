/* cf-test
purpose = "Deduce matching placement deletion from the argument list."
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
  template <class T> void *operator new(std::size_t n, T &a) {
    ++a;
    return ::operator new(n);
  }
  template <class T> void operator delete(void *p, T &a) {
    ++a;
    ::operator delete(p);
  }
};
int main() {
  int i = 40;
  try {
    new (i) S;
  } catch (int) {
    return i;
  }
  return 1;
}
