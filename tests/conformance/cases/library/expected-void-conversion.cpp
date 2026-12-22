/* cf-test
purpose = "Construction from a differently qualified void success type preserves its error and permits emplacement."
clauses = ["expected.void.cons","expected.void.assign","expected.void.obs"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <expected>
int main() {
  std::expected<void, short> x(std::unexpect, 42);
  std::expected<const void, int> y(x);
  x.emplace();
  *x;
  return y.error();
}
