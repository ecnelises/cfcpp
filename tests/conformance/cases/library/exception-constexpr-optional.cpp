/* cf-test
purpose = "Accessing an empty optional with value can transfer control to a handler in constant evaluation."
clauses = ["optional.bad.access","optional.observe","expr.const"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <optional>
constexpr int test() {
  try {
    std::optional<int> x;
    return x.value();
  } catch (const std::bad_optional_access &e) {
    return e.what() != nullptr ? 42 : 1;
  }
}
static_assert(test() == 42);
int main() { return test(); }
