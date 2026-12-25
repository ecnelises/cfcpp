/* cf-test
purpose = "A function called for the omitted argument of a handler copy cannot leak an exception to an enclosing try block."
clauses = ["except.handle", "except.terminate", "dcl.fct.default"]
mode = "run"
result = 42
hosted = true
*/
#include <exception>
#include <cstdlib>
void stop() { std::_Exit(42); }
int fail() { throw 7; }
struct X {
  X() {}
  X(const X&, int = fail()) {}
};
int main() {
  std::set_terminate(stop);
  try {
    try {
      throw X{};
    } catch (X x) {
      return 1;
    }
  } catch (int) {
    return 2;
  }
}
