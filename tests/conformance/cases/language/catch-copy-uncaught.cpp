/* cf-test
purpose = "The original exception remains uncaught during handler parameter initialization and becomes caught on entry to its body."
clauses = ["except.handle", "uncaught.exceptions"]
mode = "run"
result = 42
hosted = true
*/
#include <exception>
struct X {
  int n;
  X() : n(-1) {}
  X(const X&) : n(std::uncaught_exceptions()) {}
};
int main() {
  try {
    throw X{};
  } catch (X x) {
    return x.n == 1 && std::uncaught_exceptions() == 0 ? 42 : 1;
  }
}
