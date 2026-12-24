/* cf-test
purpose = "Copying an exception with a copyable error preserves independent error values."
clauses = ["expected.bad"]
mode = "run"
years = [23, 26]
result = 42
*/
#include <expected>

int main() {
  std::bad_expected_access<int> original(42);
  auto copy = original;
  copy.error() = 0;
  return original.error();
}
