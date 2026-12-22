/* cf-test
purpose = "An explicitly nonthrowing defaulted destructor enforces its specification on member destruction."
clauses = ["except.ctor","except.terminate","except.spec"]
mode = "run"
result = 42
hosted = true
*/
#include <exception>
#include <cstdlib>
struct A {
  ~A() noexcept(false) { throw 42; }
};
struct B {
  A a;
  ~B() noexcept = default;
};
void handler() {
  try {
    throw;
  } catch (int e) {
    std::_Exit(e);
  }
}
int main() {
  std::set_terminate(handler);
  try {
    B b;
  } catch (int value) {
    return 2;
  }
  return 1;
}
