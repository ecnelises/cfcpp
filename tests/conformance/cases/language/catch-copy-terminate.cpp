/* cf-test
purpose = "An exception escaping the copy constructor of a handler parameter enters termination even with another surrounding handler."
clauses = ["except.handle", "except.terminate"]
mode = "run"
result = 42
hosted = true
*/
#include <exception>
#include <cstdlib>
void stop() { std::_Exit(42); }
struct X {
  X() {}
  X(const X&) { throw 7; }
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
