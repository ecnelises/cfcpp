/* cf-test
purpose = "A void failure maps its error and then recovers into a result with another error type."
clauses = ["expected.void.monadic"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <expected>
int main() {
  std::expected<void, int> x(std::unexpect, 40);
  auto y = x.transform_error([](int e) { return long(e + 1); });
  int n = 0;
  auto z = y.or_else([&](long e) {
    n = int(e + 1);
    return std::expected<void, short>();
  });
  return z ? n : 1;
}
