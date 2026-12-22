/* cf-test
purpose = "An escaping second exception during unwinding invokes the active termination handler."
clauses = ["except.ctor","except.terminate"]
mode = "run"
result = 42
hosted = true
*/
#include <exception>
#include <cstdlib>
struct A {
  ~A() noexcept(false) { throw 42; }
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
    A a;
    throw 1;
  } catch (int value) {
    return value;
  }
  return 2;
}
