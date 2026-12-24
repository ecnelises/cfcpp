/* cf-test
purpose = "Retain a moved error when a C++23 void observer exception is copied beyond its handler."
clauses = ["expected.void.obs", "expected.bad", "except.throw"]
mode = "run"
years = [23]
result = 42
hosted = true
*/
#include <expected>
#include <memory>

using Error = std::unique_ptr<int>;
using Exception = std::bad_expected_access<Error>;

Exception capture() {
  std::expected<void, Error> item(std::unexpect, std::make_unique<int>(42));
  try {
    std::move(item).value();
  } catch (const Exception &failure) {
    return failure;
  }
  return Exception(nullptr);
}

int main() {
  auto saved = capture();
  const auto copy = saved;
  if (!saved.error() || !copy.error())
    return 1;
  return *std::move(copy).error();
}
