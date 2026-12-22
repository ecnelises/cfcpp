/* cf-test
purpose = "The C++26 rvalue observer for void now mandates a copyable error in addition to a moveable one."
clauses = ["expected.void.obs","expected.bad"]
mode = "diagnose"
years = [23,26]
[cxx23]
mode = "run"
result = 42
hosted = true
[cxx26]
code = "E.static_assert"
*/
#include <expected>
#include <memory>
int main() {
  std::expected<void, std::unique_ptr<int>> x(std::unexpect,
                                              std::make_unique<int>(42));
  try {
    std::move(x).value(); // cf-fail
  } catch (const std::bad_expected_access<std::unique_ptr<int>> &e) {
    return *e.error();
  }
  return 1;
}
