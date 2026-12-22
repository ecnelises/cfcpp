/* cf-test
purpose = "The checked value observer throws the stored error in the corresponding exception specialization."
clauses = ["expected.object.obs","expected.bad"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <expected>
int main() {
  std::expected<int, int> x(std::unexpect, 42);
  try {
    x.value();
  } catch (const std::bad_expected_access<int> &e) {
    return e.error();
  }
  return 1;
}
