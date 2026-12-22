/* cf-test
purpose = "A scalar exception bypasses wrapping and rethrow_if_nested has no effect."
clauses = ["except.nested"]
mode = "run"
result = 42
hosted = true
*/
#include <exception>
int main() {
  try {
    try {
      throw 1;
    } catch (...) {
      std::throw_with_nested(42);
    }
  } catch (int e) {
    std::rethrow_if_nested(e);
    return e;
  }
  return 1;
}
