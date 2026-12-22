/* cf-test
purpose = "The void base catches bad expected access objects independently of their error type."
clauses = ["expected.bad","expected.bad.void"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <expected>
int main() {
  try {
    throw std::bad_expected_access<long>(41);
  } catch (const std::bad_expected_access<void> &e) {
    return e.what() != nullptr ? 42 : 1;
  }
  return 2;
}
