/* cf-test
purpose = "An earlier member sees the outstanding exception from a later destructor."
clauses = ["except.ctor","uncaught.exceptions"]
mode = "run"
result = 42
hosted = true
*/
#include <exception>
int n;
struct A {
  ~A() { n = 2 * std::uncaught_exceptions(); }
};
struct B {
  ~B() noexcept(false) { throw 40; }
};
struct C {
  A a;
  B b;
};
int main() {
  try {
    C c;
  } catch (int x) {
    return n + x;
  }
  return 1;
}
