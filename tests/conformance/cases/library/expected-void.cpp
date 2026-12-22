/* cf-test
purpose = "Default construction of the void specialization represents success and unexpect constructs the error."
clauses = ["expected.void.cons","expected.void.obs"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <expected>
int main() {
  std::expected<void, int> x{}, y(std::unexpect, 42);
  x.value();
  return y.error();
}
