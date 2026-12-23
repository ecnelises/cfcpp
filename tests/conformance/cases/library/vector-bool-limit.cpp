/* cf-test
purpose = "Reject an excessive reservation without changing the sequence."
clauses = ["vector.bool"]
mode = "run"
result = 42
hosted = true
*/
#include <vector>
#include <type_traits>
#include <stdexcept>
int main() {
  std::vector<bool> a{1, 0};
  try {
    a.reserve(a.max_size() + 1);
    return 1;
  } catch (const std::length_error &) {
    return a.size() == 2 && a[0] ? 42 : 2;
  }
}
