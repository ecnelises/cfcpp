/* cf-test
purpose = "A bad expected access exception stores its error and supplies a diagnostic string."
clauses = ["expected.bad"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <expected>
int main() {
  try {
    throw std::bad_expected_access<int>(42);
  } catch (const std::bad_expected_access<int> &e) {
    return e.what() != nullptr ? e.error() : 2;
  }
  return 1;
}
