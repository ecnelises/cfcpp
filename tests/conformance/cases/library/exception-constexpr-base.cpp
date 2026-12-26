/* cf-test
purpose = "Virtual dispatch through the caught exception base preserves the diagnostic string in constant evaluation."
clauses = ["exception","invalid.argument","expr.const","except.handle"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <stdexcept>
constexpr int test() {
  try {
    throw std::invalid_argument("42");
  } catch (const std::exception &e) {
    return e.what()[1] - '0' + 40;
  }
}
static_assert(test() == 42);
int main() { return test(); }
