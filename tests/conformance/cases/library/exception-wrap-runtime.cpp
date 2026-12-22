/* cf-test
purpose = "A runtime_error wrapper preserves the outer diagnostic and the inner payload."
clauses = ["except.nested","runtime.error"]
mode = "run"
result = 42
hosted = true
*/
#include <exception>
#include <stdexcept>
int main() {
  try {
    try {
      throw 40;
    } catch (...) {
      std::throw_with_nested(std::runtime_error("ab"));
    }
  } catch (const std::exception &t) {
    try {
      std::rethrow_if_nested(t);
    } catch (int e) {
      return t.what()[1] - 'a' + 1 + e;
    }
  }
  return 1;
}
