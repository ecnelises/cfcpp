/* cf-test
purpose = "An rvalue failure passes through a value transformation while transferring a move-only error."
clauses = ["expected.object.monadic"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <expected>
#include <memory>
int main() {
  using R = std::expected<int, std::unique_ptr<int>>;
  R a(std::unexpect, std::make_unique<int>(42));
  auto b = std::move(a).transform([](int n) { return long(n); });
  return !b && !a && !a.error() ? *b.error() : 1;
}
