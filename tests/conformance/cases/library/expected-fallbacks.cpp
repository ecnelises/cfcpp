/* cf-test
purpose = "Value and error defaults use opposite sides of the discriminator and accept different fallback types."
clauses = ["expected.object.obs"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <expected>
int main() {
  std::expected<int, short> a(std::unexpect, 10), b(12);
  return a.value_or(5) + b.value_or(0) + a.error_or(0) +
         std::move(b).error_or(15);
}
