/* cf-test
purpose = "A destructor without an explicit specification terminates when its body propagates."
clauses = ["except.ctor","except.terminate","except.spec"]
mode = "run"
result = 42
hosted = true
*/
#include <exception>
#include <cstdlib>
struct A {
  ~A() { throw 42; }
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
  } catch (int value) {
    return 2;
  }
  return 1;
}
