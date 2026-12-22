/* cf-test
purpose = "In-place construction and unexpect select different union members."
clauses = ["expected.object.cons","expected.object.obs"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <expected>
int main() {
  std::expected<int, int> x(std::in_place, 21), y(std::unexpect, 21);
  return *x + y.error();
}
