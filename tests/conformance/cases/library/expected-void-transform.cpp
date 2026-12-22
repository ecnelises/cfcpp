/* cf-test
purpose = "A void success invokes a nullary callable and transforming to void retains success."
clauses = ["expected.void.monadic","expected.object.monadic"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <expected>
int main() {
  std::expected<void, int> x;
  int calls = 0;
  auto y = x.transform([&] { ++calls; }).and_then([] {
    return std::expected<int, int>(40);
  });
  auto z = y.transform([&](int) { ++calls; });
  if (!z)
    return 1;
  return *y + calls;
}
